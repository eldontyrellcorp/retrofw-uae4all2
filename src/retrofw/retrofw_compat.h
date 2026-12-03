/*
 * RetroFW compatibility layer for uae4all2.
 *
 * uae4all2's maintained code path is the Android one (ANDROIDSDL), which
 * expects the Pandora/Android key scheme and a few SDL_ANDROID_* calls.
 * This header (force-included in every C/C++ file) turns those calls into
 * no-ops and remaps the RetroFW handheld buttons onto that key scheme.
 *
 *  RetroFW button  (SDL key)   ->  uae4all2 key   (meaning)
 *  A               LCTRL       ->  PAGEDOWN       joystick fire / left click
 *  B               LALT        ->  END            2nd fire / right click
 *  X               SPACE       ->  HOME           autofire
 *  Y               LSHIFT      ->  PAGEUP         (Y)
 *  L               TAB         ->  F13            (L)
 *  R               BACKSPACE   ->  RCTRL          (R)
 *  SELECT          ESCAPE      ->  F12            emulator menu
 *  START           RETURN      ->  F11            input mode (joystick/mouse)
 *  SELECT+START                ->  F15            virtual keyboard
 */
#ifndef RETROFW_COMPAT_H
#define RETROFW_COMPAT_H
#ifdef RETROFW

#ifdef __cplusplus
#include <SDL.h>
extern "C" {
#else
#include <SDL.h>
#endif

int    retrofw_PollEvent(SDL_Event *ev);
int    retrofw_WaitEvent(SDL_Event *ev);
Uint8 *retrofw_GetKeyState(int *numkeys);

#ifdef __cplusplus
}
#endif

#ifndef RETROFW_INPUT_IMPL
#define SDL_PollEvent   retrofw_PollEvent
#define SDL_WaitEvent   retrofw_WaitEvent
#define SDL_GetKeyState retrofw_GetKeyState
#endif

/* Android on-screen keyboard API: nothing to do on a handheld */
#define SDL_ANDROID_SCREENKEYBOARD_BUTTON_TEXT 0
#define SDL_ANDROID_SCREENKEYBOARD_BUTTON_DPAD 1
#define SDL_ANDROID_SCREENKEYBOARD_BUTTON_0 2
#define SDL_ANDROID_SCREENKEYBOARD_BUTTON_1 3
#define SDL_ANDROID_SCREENKEYBOARD_BUTTON_2 4
#define SDL_ANDROID_SCREENKEYBOARD_BUTTON_3 5
#define SDL_ANDROID_SCREENKEYBOARD_BUTTON_4 6
#define SDL_ANDROID_SCREENKEYBOARD_BUTTON_5 7
#define SDL_ANDROID_SetScreenKeyboardShown(x)            ((void)0)
#define SDL_ANDROID_SetScreenKeyboardFloatingJoystick(x) ((void)0)
#define SDL_ANDROID_SetScreenKeyboardButtonPos(b, p)     ((void)0)
#define SDL_ANDROID_SetScreenKeyboardButtonShown(b, s)   ((void)0)
#define SDL_ANDROID_ToggleScreenKeyboardTextInput(x)     ((void)0)
#define SDL_ANDROID_GetScreenKeyboardShown()             0

#endif /* RETROFW */
#endif
