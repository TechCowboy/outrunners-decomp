/**
 *    Name:        sound.h
 *    Description: the sound program's variables, tables, structures and functions
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    28-12-2026
 *    Author:      Sebastian Toyos
 *
 *    OutRunners (arcade, Sega System Multi 32): the sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#ifndef ORUNNERS_SOUND_H
#define ORUNNERS_SOUND_H

#include "sound/support.h"
#include "sound/layer.h"

/* the program's data */

/* a note number (0-255, transposed) gives its note code: semitone 0-11 in the low 4 bits, octave in the high 4; read
   by play_midi_message */
extern const void *note_codes_data;
#define note_codes ((const uint8_t *)note_codes_data)
/* by engine revs (0-255): the engine's attenuation, from which the screen's engine_loudness is taken; read by
   set_engine_pitch */
extern const void *engine_levels_data;
#define engine_levels ((const uint8_t *)engine_levels_data)

/* the sound program's structures */

/* one instrument part of a screen's MIDI, 13 a screen: 8 of music, then those of channels 10-14 (effects and fades);
   loaded from a sound set and played by play_midi_message. pad_: bytes of the part that nothing in the C reads or
   writes by name, copied with it from the sound set */
struct midi_part
{
	uint8_t flags;             /* bit 7 the part takes messages, bit 0 its volume ignores the screen's music_volume */
	uint8_t midi_channel;      /* the channel (0-15) whose messages the part plays */
	uint8_t volume;            /* the part's own volume, 0-255 (255 full), set by the volume controller */
	uint8_t program;           /* below 240 an index of instruments, from 240 on drum kit 0-15 (drum_kits); changed
	                              by a program change */
	uint8_t transpose;         /* added to each note number the part plays, wrapping within 0-255 */
	uint8_t pad_05[0x1];
	uint8_t lfo_frequency;     /* vibrato speed of the part's sampled notes (bits 3-5), joined with the modulation
	                              depth by set_voice_modulation */
	uint8_t pad_07[0x1];
	uint8_t effective_volume;  /* volume scaled by the screen's music_volume unless flags bit 0 is set; applied to
	                              the part's notes, 0 silent */
	uint8_t bend_range;        /* which of the bend_range_tables a pitch bend goes through */
};

/* one note of the sound: voices 0-23 sampled, 24-29 the synthesizer's; taken for a note on, freed by a note off, a
   stop or the sustain pedal's release */
struct voice
{
	uint8_t flags;             /* 0 free; bit 6 in use, bit 4 a drum note, bit 3 the screen, bit 1 held by the
	                              sustain pedal, bit 0 to be stopped by stop_flagged_voices */
	uint8_t layer_voice;       /* the sound layer's voice it plays on, from layer_voices; bit 7 set means the
	                              synthesizer (number in bits 0-2) */
	uint8_t note;              /* note code of the note playing, matched by note off and used to retune it */
	uint8_t midi_channel;      /* channel (0-15) of the note, matched by the channel's messages; 0 once freed */
	uint8_t drum_timeout;      /* passes of drum_timeout_tick (about 21 a second) left before a drum note is stopped;
	                              set only for drum notes */
	uint8_t level;             /* the note's level from its velocity, scaled by the part's effective_volume when the
	                              volume changes */
	uint8_t allocation_order;  /* age of a sampled voice, 0 the oldest, taken over when none is free; drum notes off
	                              channel 15 start at 255, left out of the count */
	uint8_t tune;              /* the key split's tune, added with the pitch bend when the note is retuned */
	uint8_t octave_shift;      /* the key split's octave, added to the high byte of the pitch when retune_voice
	                              recomputes it (16 is one octave) */
};

/* plays one sequence of the data into a screen's MIDI queue: per screen 8 of them, the music's first, then 7 for
   effects; stepped by sequence_tick 868 times a second each */
struct sequence_player
{
	uint8_t flags;                /* bit 7 playing, bit 6 read the next event at once, bit 5 has a playlist, bit 4
	                                 playlist entries are sound commands (never set), bits 0-3 priority */
	const uint8_t *position;      /* next byte of the sequence to read, in the program's data */
	uint8_t delta_time_high;      /* high byte of the player's steps left until its next event */
	uint8_t delta_time_low;       /* low byte of the player's steps left until its next event; 1 on a start, to read
	                                 at once */
	uint8_t meta_51_value;        /* value of the last meta event of type 81 (tempo in MIDI), a negative one as sign
	                                 and magnitude; nothing reads it */
	uint8_t running_status;       /* last status byte of the sequence, used again for an event that starts with a
	                                 data byte */
	uint8_t fade_volume;          /* music volume last sent by the sequence (0-127); fade_music_volume lowers it by
	                                 one a step of the fade */
	uint8_t fade_speed;           /* calls to skip between fade steps, 0 no fade; the game's music_fade sets it on a
	                                 music player (sound_run) */
	uint8_t fade_wait;            /* calls left until the next fade step */
	uint8_t fade_channel_volume;  /* channel volume that fade_player_volume lowers and sends on channel 10; nothing
	                                 else sets it */
	const uint8_t *playlist;      /* next entry of the playlist, taken when the sequence ends (flags bit 5) */
};

/* one tyre noise of the tyre_noises table; update_tyre_noise takes it when the game asks by number */
struct tyre_noise
{
	uint8_t sample;    /* sample the screen's tyre voice plays; a request for the one already sounding only renews
	                      its time */
	uint8_t pitch;     /* the sample's pitch: octave in the high 4 bits, upper part of the step in the low 4 */
	uint8_t level;     /* attenuation in bits 7-1 (0 the loudest); bit 0 set applies it at once, else the voice
	                      glides to it */
	uint8_t duration;  /* main loop passes (2623 a second) the noise lasts after its last request */
};

/* one range of an instrument's notes and how it sounds; play_midi_message takes the first whose top reaches the note */
struct key_split
{
	uint8_t top;     /* highest transposed note number of the range; on a synthesizer instrument's first one, the
	                    volume changes pass it as the patch */
	uint8_t sample;  /* sample number played for the range; on a synthesizer instrument's first split, the patch
	                    number */
	uint8_t tune;    /* fine tuning of the range's sample, in entries of its pitch table */
	uint8_t octave;  /* added to the high byte of the sample's pitch (16 is one octave) */
};

/* an instrument of the instruments table, chosen by a part's program: flags, then its key splits */
struct instrument
{
	uint8_t flags;              /* bit 1 a synthesizer instrument, else a sampled one */
	struct key_split splits[];  /* the instrument's key splits, in rising order of top */
};

/* one note of a drum kit (drum_kits), indexed by MIDI note number before any transpose */
struct drum_note
{
	uint8_t pitch;    /* high byte of the sample's pitch: octave in the high 4 bits, upper part of the step below */
	uint8_t timeout;  /* passes of drum_timeout_tick (about 21 a second) before the drum note is stopped */
	uint8_t sample;   /* sample number of the drum, 255 the note makes no sound */
};

/* a screen's ring of MIDI bytes: the sequence players write at the screen's midi_write, handle_midi_message reads at
   midi_read */
struct midi_queue
{
	uint8_t bytes[0x100];  /* the ring's 256 bytes; the one-byte read and write indices wrap around it */
};

/* the program's data's tables of records, by name: name[i].field */

/* for each of the program's 30 voices, the sound layer's voice it plays on (128 and up the synthesizer's); read by
   init_voice_channels and by sound_layer_silence */
extern const void *layer_voices_data;
#define layer_voices ((const uint8_t *)(layer_voices_data))
/* one table per semitone (0-11), indexed by the signed pitch bend: the synthesizer's frequency value before the
   octave; read by start_synth_note and retune_synth_voice */
extern const void *synth_pitch_tables_data;
#define synth_pitch_tables ((const uint16_t *const *)synth_pitch_tables_data)
/* the sound sets: 8 music parts, a sample set byte and the 5 parts of channels 10-14; set 0 at init (init_parts),
   others chosen by a controller in play_midi_message */
extern const void *part_templates_data;
#define part_templates ((const uint8_t *const *)part_templates_data)
/* the instruments (flags and key splits) indexed by a part's program; read at note on, note off and the
   synthesizer's volume changes */
extern const void *instruments_data;
#define instruments ((const struct instrument *const *)instruments_data)
/* indexed by a note on's velocity: the note's level, the larger the louder; read by play_midi_message */
extern const void *velocity_levels_data;
#define velocity_levels ((const uint8_t *)(velocity_levels_data))
/* one table per semitone (0-11), indexed by pitch bend plus tune: the sampled pitch before the note's octave; read
   by take_voice and retune_voice */
extern const void *sample_pitch_tables_data;
#define sample_pitch_tables ((const uint16_t *const *)sample_pitch_tables_data)
/* a table per bend range (part's bend_range), indexed by how far the wheel is from centre (0-255): the size of the
   bend in pitch table entries; read by play_midi_message */
extern const void *bend_range_tables_data;
#define bend_range_tables ((const uint8_t *const *)bend_range_tables_data)
/* the drum kits, indexed by a part's program less 240; each an array of drum_note by MIDI note */
extern const void *drum_kits_data;
#define drum_kits ((const struct drum_note *const *)drum_kits_data)
/* by engine revs (0-255): the pitch of the engine's sample, to which set_engine_pitch adds a random amount when its
   octave is negative */
extern const void *engine_pitches_data;
#define engine_pitches ((const uint16_t *)(engine_pitches_data))
/* revs values that engine_sweep_tick plays on screen 1's engine, walked up and then down; a 0 turns the walk round */
extern const void *engine_sweep_revs_data;
#define engine_sweep_revs ((const uint8_t *)(engine_sweep_revs_data))
/* the tyre noises, indexed by the requested number less 1; read by update_tyre_noise */
extern const void *tyre_noises_data;
#define tyre_noises ((const struct tyre_noise *)(tyre_noises_data))
/* for each song number, its record saying where its sequence is; read by start_song */
extern const void *songs_data;
#define songs ((const uint8_t *const *)songs_data)
/* for each sound command the game sends, its header: a flags byte (effect, sequence or playlist, priority) and what
   it plays; read by start_sound */
extern const void *sound_commands_data;
#define sound_commands ((const uint8_t *const *)sound_commands_data)

/* a screen's MIDI reading state and what its 16 channels hold: read position, running status, music volume, bends
   and controls */
struct midi_screen
{
	uint8_t midi_read;               /* index in the screen's midi_queue of the last byte read */
	uint8_t midi_status;             /* last status byte read: the event in the high 4 bits, the channel in the low 4 */
	uint8_t music_volume;            /* music volume, 0-255, of the screen's parts without flags bit 0; 255 at start,
	                                    set by the music volume controller */
	uint16_t pitch_bends[0x10];      /* each channel's pitch bend, signed, in pitch table entries; added when a note
	                                    starts */
	uint8_t channel_controls[0x10];  /* each channel's controls: bit 7 sustain pedal down, bits 0-6 the modulation
	                                    (vibrato depth) */
};

/* the whole state of the sound program, cleared by sound_reset; sound_tick and sound_pass run on it */
struct sound
{
	struct midi_screen midi_screens[2];           /* MIDI reading state of each screen, screen 1 first */
	uint8_t sample_or_patch;                      /* sample number, or synthesizer patch, of the note being started */
	uint8_t drum_timeout_wait;                    /* timer ticks (3472 a second) left of the 140 before the next pass
	                                                 over the voices' drum_timeout */
	uint8_t drum_timeout_spare;                   /* cleared by sound_init; nothing reads it */
	uint8_t note_code;                            /* note code of the message's note: given to the voice started,
	                                                 matched against voices on a note off */
	uint8_t note_level;                           /* level of the note being started; for the synthesizer, then the
	                                                 attenuation (0-127) passed to the sound layer */
	int16_t pitch_bend;                           /* the last pitch bend, signed, in pitch table entries; read by
	                                                 retune_voice and retune_synth_voice */
	uint8_t drum_timeout_pass;                    /* bit 0 set while drum_timeout_tick is going through the voices */
	struct voice *drum_timeout_cursor;            /* voice the drum time-out pass counts down on its next tick */
	uint8_t drum_timeout_voices_left;             /* counts down from 25 during a drum time-out pass: one sampled
	                                                 voice a tick, then a tick that ends it */
	uint8_t voice_modulation;                     /* vibrato depth (bits 0-2) for the voices being set; for a
	                                                 synthesizer note on also the screen's side bits (64 or 128) */
	uint8_t drum_pitch;                           /* high byte of the pitch of the drum note being started */
	uint8_t synth_voice;                          /* synthesizer voice number given to the sound layer's synth calls */
	uint8_t sampled_voices_used;                  /* sampled voices in the age count; the next one taken gets it as
	                                                 its allocation_order */
	struct voice *next_voice;                     /* where take_voice starts looking for a free sampled voice: the
	                                                 one after the last free one taken */
	uint8_t sets_by_screen;                       /* set of samples of each screen's numbers: screen 1 in bits 0-2,
	                                                 screen 2 in bits 3-5; changed with a sound set */
	uint8_t split_tune;                           /* tune of the key split of the note being started */
	uint8_t split_octave;                         /* octave of the key split of the note being started */
	uint8_t note_number;                          /* transposed note number of the note on, compared with each key
	                                                 split's top */
	struct midi_queue midi_queues[2];             /* MIDI bytes waiting for each screen, screen 1 first */
	struct midi_part midi_parts[26];              /* the parts, 13 a screen: screen 1's from 0, screen 2's from 13 */
	struct voice voices[30];                      /* the notes' voices: 0-23 sampled, 24-29 the synthesizer's */
	uint8_t engine_sweep_on;                      /* non-zero runs the engine sweep test on screen 1's engine;
	                                                 nothing sets it */
	uint8_t engine_sweep_wait;                    /* ticks left until the sweep's next revs, reloaded with 64 */
	const uint8_t *engine_sweep_position;         /* where the sweep is in engine_sweep_revs */
	uint8_t engine_sweep_down;                    /* direction of the sweep: 0 up the table, 255 down */
	struct sequence_player sequence_players[16];  /* the players: 0-7 screen 1, 8-15 screen 2; in each, the first
	                                                 plays music, the other seven effects */
};

extern struct sound *sound;  /* the sound program's state, which all its functions read and write through this
                                pointer */

/* engine.c: the engine and tyre noise of each screen's car */
void update_engine(uint8_t screen);
void start_engine(uint8_t screen);
void set_engine_pitch(uint8_t revs, uint8_t loudness, uint8_t screen);
void set_engine_sample(uint8_t screen, uint8_t sample);
void engine_sweep_tick(void);
void update_tyre_noise(uint8_t screen);
void start_tyre_noise(uint8_t screen, struct sound_screen *page, const struct tyre_noise *noise);

/* main.c: the sound program's frame: the reset, the tick, the pass and sound_init */
void sound_reset(void);
void sound_tick(void);
void sound_pass(void);
void drum_timeout_tick(void);
void sound_init(void);
void init_voice_channels(void);
void init_parts(void);

/* midi.c: the MIDI messages of each screen's queue for its parts: note on and off, pitch bend, controllers, programs; the voices they take */
void handle_midi_message(uint8_t screen);
void skip_midi_data(uint8_t screen, uint8_t first_byte);
void play_midi_message(uint8_t screen, uint8_t message_byte, struct midi_part *part);
void cut_open_hi_hat(uint8_t screen, uint8_t velocity_then_timeout, struct midi_part *part);
void take_voice(uint8_t screen, uint8_t velocity_then_timeout, struct midi_part *part);
void release_note(uint8_t screen, struct midi_part *part);
void retune_voice(struct voice *voice);
void set_voice_modulation(uint8_t screen, struct voice *voice, struct midi_part *part, uint8_t count_left);
uint8_t read_midi_byte(uint8_t screen);
void stop_flagged_voices(void);
uint16_t multiply_bytes(uint8_t factor, uint8_t value);
struct voice *reset_next_voice(void);

/* sequences.c: the sequence players and the playlist: their tick, their events into the MIDI queues, the sound commands, the music's fade */
void sequence_tick(void);
const uint8_t *playlist_command(const uint8_t *playlist, struct sequence_player *player, struct sound_screen *page, struct midi_queue *queue, uint8_t *p_playlist_byte);
uint8_t step_player(struct sequence_player *player_address, struct sound_screen *page, uint8_t write_index, struct midi_queue *queue);
uint8_t chain_next_event(struct sequence_player *player, uint8_t data_byte);
void clear_player_end_flag(struct sound_screen *page);
void poll_sound_commands(void);
void take_sound_command(struct sequence_player *player_address, struct sound_screen *page, uint8_t command);
void start_sound(struct sequence_player *player, uint8_t command);
void start_song(struct sequence_player *player, uint8_t song);
void start_sequence(const uint8_t *header, struct sequence_player *player);
struct sequence_player *select_channel_player(const uint8_t *header, struct sequence_player *player);
struct sequence_player *clear_player(struct sequence_player *player);
uint8_t fade_music_volume(struct sequence_player *player, struct sound_screen *page, uint8_t write_index, struct midi_queue *queue);
uint8_t fade_player_volume(struct sequence_player *player, struct sound_screen *page, uint8_t write_index, struct midi_queue *queue);

/* voices.c: the synthesizer's voices: starting a note, retuning, stopping, their volume and patches */
void start_synth_note(uint8_t note, uint16_t midi_channel, uint16_t *pitch_bends);
void retune_synth_voice(struct voice *voice, uint8_t layer_voice);
void stop_synth_voice(struct voice *voice);
void apply_synth_music_volume(uint8_t layer_voice, struct voice *voice_field, struct midi_part *part);
void apply_synth_channel_volume(uint8_t layer_voice, struct voice *voice_field, struct midi_part *part);

#endif
