/* RetroFW button remapping, see retrofw_compat.h */
#define RETROFW_INPUT_IMPL
#include "retrofw_compat.h"
#include <string.h>
#include <stdio.h>
/* retrofw_compat.h is force-included (-include) before this file's own
   #define, so the redirections are active here: undo them, this file must
   call the real SDL functions. */
#undef SDL_PollEvent
#undef SDL_WaitEvent
#undef SDL_GetKeyState

static SDLKey map_key(SDLKey k)
{
	switch (k) {
	case SDLK_LCTRL:     return SDLK_PAGEDOWN;
	case SDLK_LALT:      return SDLK_END;
	case SDLK_SPACE:     return SDLK_HOME;
	case SDLK_LSHIFT:    return SDLK_PAGEUP;
	case SDLK_TAB:       return SDLK_F13;
	case SDLK_BACKSPACE: return SDLK_RCTRL;
	case SDLK_ESCAPE:    return SDLK_F12;
	case SDLK_RETURN:    return SDLK_F11;
	default:             return k;
	}
}

static int select_down = 0, start_down = 0, combo = 0;

/* Returns 0 if the event must be swallowed. */
static int translate(SDL_Event *ev)
{
	if (ev->type != SDL_KEYDOWN && ev->type != SDL_KEYUP)
		return 1;
	int down = ev->type == SDL_KEYDOWN;
	SDLKey k = ev->key.keysym.sym;

	if (k == SDLK_ESCAPE) select_down = down;
	if (k == SDLK_RETURN) start_down = down;

	/* SELECT+START -> virtual keyboard (F15). The first of the two buttons
	   has already been sent; the second one is replaced by F15. */
	if (down && select_down && start_down && (k == SDLK_ESCAPE || k == SDLK_RETURN)) {
		combo = 1;
		ev->key.keysym.sym = SDLK_F15;
		ev->key.keysym.unicode = 0;
		return 1;
	}
	if (!down && combo && (k == SDLK_ESCAPE || k == SDLK_RETURN)) {
		if (!select_down && !start_down) {
			combo = 0;
			ev->key.keysym.sym = SDLK_F15;
			return 1;
		}
		/* release of the first button of the combo: still deliver it */
	}

	ev->key.keysym.sym = map_key(k);
	if (ev->key.keysym.sym != k)
		ev->key.keysym.unicode = 0;
	return 1;
}

#ifdef RETROFW_SELFTEST
void retrofw_selftest_step(void);
#define SELFTEST_STEP() retrofw_selftest_step()
#else
#define SELFTEST_STEP() ((void)0)
#endif

int retrofw_PollEvent(SDL_Event *ev)
{
	int r;
	SELFTEST_STEP();
	while ((r = SDL_PollEvent(ev)) != 0) {
		if (ev == NULL || translate(ev)) {
#ifdef RETROFW_SELFTEST
			if (ev && (ev->type == SDL_KEYDOWN || ev->type == SDL_KEYUP))
				fprintf(stderr, "[ev] type=%d sym=%d\n", ev->type, ev->key.keysym.sym);
#endif
			return r;
		}
	}
	return 0;
}

int retrofw_WaitEvent(SDL_Event *ev)
{
	int r;
	while ((r = SDL_WaitEvent(ev)) != 0) {
		if (ev == NULL || translate(ev))
			return r;
	}
	return 0;
}

Uint8 *retrofw_GetKeyState(int *numkeys)
{
	static Uint8 shadow[SDLK_LAST];
	int n, i;
	SELFTEST_STEP();
	Uint8 *real = SDL_GetKeyState(&n);
	if (n > SDLK_LAST) n = SDLK_LAST;
	memcpy(shadow, real, n);
	/* remove the physical keys, then set their logical counterparts */
	static const SDLKey phys[] = { SDLK_LCTRL, SDLK_LALT, SDLK_SPACE, SDLK_LSHIFT,
	                               SDLK_TAB, SDLK_BACKSPACE, SDLK_ESCAPE, SDLK_RETURN };
	for (i = 0; i < (int)(sizeof(phys)/sizeof(phys[0])); i++)
		shadow[phys[i]] = 0;
	for (i = 0; i < (int)(sizeof(phys)/sizeof(phys[0])); i++)
		if (real[phys[i]])
			shadow[map_key(phys[i])] = 1;
	if (real[SDLK_ESCAPE] && real[SDLK_RETURN]) {
		shadow[SDLK_F12] = shadow[SDLK_F11] = 0;
		shadow[SDLK_F15] = 1;
	}
	if (numkeys) *numkeys = n;
	return shadow;
}

#ifdef RETROFW_SELFTEST
/* Desktop smoke-test only (never built for the device): replays a key script
   from $RETROFW_SCRIPT, e.g. "wait:500,tap:ESCAPE,shot:/tmp/a.bmp,quit".
   Physical RetroFW keys are injected, so the remapping is exercised too. */
#include <stdio.h>
#include <stdlib.h>
static SDLKey keyname(const char *n)
{
	static const struct { const char *n; SDLKey k; } t[] = {
		{"UP",SDLK_UP},{"DOWN",SDLK_DOWN},{"LEFT",SDLK_LEFT},{"RIGHT",SDLK_RIGHT},
		{"A",SDLK_LCTRL},{"B",SDLK_LALT},{"X",SDLK_SPACE},{"Y",SDLK_LSHIFT},
		{"L",SDLK_TAB},{"R",SDLK_BACKSPACE},{"SELECT",SDLK_ESCAPE},{"START",SDLK_RETURN}};
	unsigned i;
	for (i = 0; i < sizeof(t)/sizeof(t[0]); i++) if (!strcmp(t[i].n, n)) return t[i].k;
	return SDLK_UNKNOWN;
}
static void push_key(SDLKey k, int down)
{
	SDL_Event e; memset(&e, 0, sizeof(e));
	e.type = down ? SDL_KEYDOWN : SDL_KEYUP;
	e.key.state = down ? SDL_PRESSED : SDL_RELEASED;
	e.key.keysym.sym = k;
	SDL_PushEvent(&e);
	Uint8 *ks = SDL_GetKeyState(NULL); ks[k] = down; /* dummy driver: keep keystate in sync */
}
void retrofw_selftest_step(void)
{
	static char *script = NULL, *cur = NULL;
	static Uint32 next = 0;
	if (!script) { const char *s = getenv("RETROFW_SCRIPT"); if (!s) return; script = cur = strdup(s); next = SDL_GetTicks(); }
	if (!cur || !*cur || SDL_GetTicks() < next) return;
	char tok[256]; size_t n = strcspn(cur, ","); if (n > 255) n = 255;
	memcpy(tok, cur, n); tok[n] = 0; cur += n; if (*cur == ',') cur++;
	char *arg = strchr(tok, ':'); if (arg) *arg++ = 0;
	fprintf(stderr, "[selftest] %s %s\n", tok, arg ? arg : "");
	if (!strcmp(tok, "wait")) next = SDL_GetTicks() + atoi(arg);
	else if (!strcmp(tok, "down")) push_key(keyname(arg), 1);
	else if (!strcmp(tok, "up")) push_key(keyname(arg), 0);
	else if (!strcmp(tok, "tap")) { push_key(keyname(arg), 1); push_key(keyname(arg), 0); next = SDL_GetTicks() + 150; }
	else if (!strcmp(tok, "shot")) SDL_SaveBMP(SDL_GetVideoSurface(), arg);
	else if (!strcmp(tok, "quit")) exit(0);
}
#endif
