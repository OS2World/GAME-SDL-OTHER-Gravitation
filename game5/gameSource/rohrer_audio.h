/* rohrer_audio.h - the SDL 1.2 audio calls of Jason Rohrer's games, on SDL3 (public domain). */
#ifndef ROHRER_AUDIO_H
#define ROHRER_AUDIO_H
#include <SDL3/SDL.h>
#define AUDIO_S16 SDL_AUDIO_S16
typedef struct {
    int freq;
    SDL_AudioFormat format;
    Uint8 channels;
    Uint16 samples;
    void (*callback)(void *userdata, Uint8 *stream, int len);
    void *userdata;
} R_AudioSpec;
typedef SDL_AudioSpec R_RealSpec;
#define SDL_AudioSpec R_AudioSpec
static R_AudioSpec r_spec;
static SDL_AudioStream *r_stream;
static void SDLCALL r_feed(void *unused, SDL_AudioStream *stream, int more, int total)
{
    static Uint8 buf[4096];
    (void)unused; (void)total;
    while (more > 0) {
        int n = more < (int)sizeof buf ? more : (int)sizeof buf;
        n = (n + 3) & ~3;
        r_spec.callback(r_spec.userdata, buf, n);
        SDL_PutAudioStreamData(stream, buf, n);
        more -= n;
    }
}
static SDL_INLINE int R_OpenAudio(R_AudioSpec *want, void *unused)
{
    R_RealSpec s;
    (void)unused;
    r_spec = *want;
    s.freq = want->freq; s.format = want->format; s.channels = want->channels;
    SDL_InitSubSystem(SDL_INIT_AUDIO);
    r_stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &s, r_feed, NULL);
    return r_stream ? 0 : -1;
}
#define SDL_OpenAudio R_OpenAudio
#define SDL_PauseAudio(p) do { if (r_stream) { if (p) SDL_PauseAudioStreamDevice(r_stream); else SDL_ResumeAudioStreamDevice(r_stream); } } while (0)
#define SDL_LockAudio() do { if (r_stream) SDL_LockAudioStream(r_stream); } while (0)
#define SDL_UnlockAudio() do { if (r_stream) SDL_UnlockAudioStream(r_stream); } while (0)
#define SDL_CloseAudio() do { if (r_stream) SDL_DestroyAudioStream(r_stream); r_stream = NULL; } while (0)

/* joysticks: SDL 1.2 counted and opened them by position */
static SDL_INLINE int R_NumJoysticks(void)
{
    int n = 0;
    SDL_InitSubSystem(SDL_INIT_JOYSTICK);
    SDL_free(SDL_GetJoysticks(&n));
    return n;
}
static SDL_INLINE SDL_Joystick *R_OpenJoystick(int index)
{
    int n = 0;
    SDL_JoystickID *ids = SDL_GetJoysticks(&n);
    SDL_Joystick *j = (ids && index < n) ? SDL_OpenJoystick(ids[index]) : NULL;
    SDL_free(ids);
    return j;
}
#define SDL_NumJoysticks R_NumJoysticks
#define SDL_OpenJoystick R_OpenJoystick
#define SDL_INIT_NOPARACHUTE 0
#endif
