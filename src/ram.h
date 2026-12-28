/**
 *    Name:        ram.h
 *    Description: the game's variables, tables, board registers and structures
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    28-12-2026
 *    Author:      Sebastian Toyos
 *
 *    OutRunners (arcade, Sega System Multi 32): the game's V70 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#ifndef ORUNNERS_RAM_H
#define ORUNNERS_RAM_H

#include "sound/requests.h"

/* the game's variables in work RAM, by their addresses (the fields of struct game, at the end);
   SCREEN_1 and SCREEN_2 are the blocks of the two screens, which the code reaches through screen
   (R25 of the task that runs each) */
#define GAME_VARIABLES 0x20E000u
#define SCREEN_1 0x208000u
#define RACE_1 0x20FB00u
#define RACE_2 0x20FB80u
#define RACE_COPY_1 0x20FC00u
#define RACE_COPY_2 0x20FC80u
#define SCREEN_2 0x218000u

/* work RAM as one family of functions uses it (their scratch variables) */

/* the program's data */

/* 16 bytes of the program's data that boot writes, one by one, to addresses the machine does not use */
extern const void *boot_e00000_bytes_data;
#define boot_e00000_bytes ((const uint8_t *)boot_e00000_bytes_data)
/* 4 bytes of the program's data that boot writes, one by one, to a second group of addresses the machine does not
   use */
extern const void *boot_e80000_bytes_data;
#define boot_e80000_bytes ((const uint8_t *)boot_e80000_bytes_data)
/* 12 bytes boot writes one by one to the interrupt controller to set it up */
extern const void *boot_interrupt_control_bytes_data;
#define boot_interrupt_control_bytes ((const uint8_t *)boot_interrupt_control_bytes_data)
/* each seat's credits record, indexed by the screen; read by check_game_start to take a credit on START */
extern const void *seat_credits_addresses_data;
#define seat_credits_addresses ((struct seat_credits *const *)seat_credits_addresses_data)
/* by the screen whose turn it is: where the low and high calibration pairs of its analog inputs start; read by
   read_switches_and_analog */
extern const void *analog_calibration_addresses_data;
#define analog_calibration_addresses ((uint8_t *const *)analog_calibration_addresses_data)
/* how many analog inputs read_switches_and_analog converts on a turn, indexed by the screen */
extern const void *analog_input_counts_data;
#define analog_input_counts ((const uint8_t *)analog_input_counts_data)
/* a list for each machine_count, indexed by a screen's car number: the first car its attract mode presents
   (next_attract_car); read by second_task */
extern const void *first_attract_car_lists_data;
#define first_attract_car_lists ((const uint8_t *const *)first_attract_car_lists_data)
/* the two texts isdn_status_update alternates every 8 task frames while the ISDN connection is awaited: ISDN
   CONECTING (sic) blinking */
extern const void *isdn_connecting_texts_data;
#define isdn_connecting_texts ((const struct text_layer_record *const *)isdn_connecting_texts_data)
/* text shown by isdn_status_update when the ISDN connection has failed */
extern const void *isdn_failed_text_data;
#define isdn_failed_text (*(const struct text_layer_record *const *)isdn_failed_text_data)
/* first text shown by isdn_status_update once the ISDN link is connected, before the player counts */
extern const void *isdn_success_text_data;
#define isdn_success_text (*(const struct text_layer_record *const *)isdn_success_text_data)
/* THIS SIDE label of the ISDN result, beside which isdn_status_update prints the players on this side */
extern const void *isdn_this_side_text_data;
#define isdn_this_side_text (*(const struct text_layer_record *const *)isdn_this_side_text_data)
/* OTHER SIDE label of the ISDN result, beside which isdn_status_update prints the players on the other side */
extern const void *isdn_other_side_text_data;
#define isdn_other_side_text (*(const struct text_layer_record *const *)isdn_other_side_text_data)
/* TOTAL label of the ISDN result, beside which isdn_status_update prints the players of both sides */
extern const void *isdn_total_text_data;
#define isdn_total_text (*(const struct text_layer_record *const *)isdn_total_text_data)
/* animation of the presented car's picture, one for each of the eight cars, indexed by screen attract_car
   (car_presentation_update) */
extern const void *attract_car_picture_animations_data;
#define attract_car_picture_animations ((const uint16_t *)attract_car_picture_animations_data)
/* number in scene_palettes of the colours behind each presented car, indexed by screen attract_car
   (game_mode_car_presentation) */
extern const void *attract_car_scene_palettes_data;
#define attract_car_scene_palettes ((const uint8_t *)attract_car_scene_palettes_data)
/* palette lists of the car presentation, closed by NULL; car_presentation_update queues one each frame, round and
   round, so the colours cycle */
extern const void *car_presentation_palette_cycle_data;
#define car_presentation_palette_cycle ((const struct palette_block_list *const *)car_presentation_palette_cycle_data)
/* name of each of the eight cars (MAD POWER to WILD CHASER), indexed by screen attract_car; car_name_start makes a
   letter object for each character */
extern const void *attract_car_names_data;
#define attract_car_names ((const uint8_t *const *)attract_car_names_data)
/* tile bank of the ranking's picture, by background number; written by ranking_background_load */
extern const void *ranking_background_tile_banks_data;
#define ranking_background_tile_banks ((const uint8_t *)ranking_background_tile_banks_data)
/* by screen: the mixer priorities of its two tilemaps; ranking_background_load sets the first one to 1 and the
   second to 0 (off) */
extern const void *ranking_mixer_addresses_data;
#define ranking_mixer_addresses ((uint16_t *const *)ranking_mixer_addresses_data)
/* by screen: four tilemap page numbers, a byte each from the top: where ranking_background_load unpacks the picture,
   and what it shows */
extern const void *ranking_background_page_numbers_data;
#define ranking_background_page_numbers ((const uint32_t *)ranking_background_page_numbers_data)
/* by screen: the x scroll the ranking's picture starts at, set by ranking_background_load */
extern const void *ranking_background_scroll_xs_data;
#define ranking_background_scroll_xs ((const uint16_t *)ranking_background_scroll_xs_data)
/* characters of the name entry's drum, by index 0-31: A-Z ! ? . right arrow, left arrow and ED; read as drum frame
   and as the letter of the name */
extern const void *name_entry_letters_data;
#define name_entry_letters ((const uint8_t *)name_entry_letters_data)
/* background number of the ranking's picture, by course (screen record_course), read by ranking_background_load */
extern const void *course_backgrounds_data;
#define course_backgrounds ((const uint8_t *)course_backgrounds_data)
/* x each of the 11 characters of a ranking record line starts at, off the left edge, by index; it then slides in */
extern const void *ranking_record_character_xs_data;
#define ranking_record_character_xs ((const uint16_t *)ranking_record_character_xs_data)
/* y of each of the 11 characters of a ranking record line, by index */
extern const void *ranking_record_character_ys_data;
#define ranking_record_character_ys ((const uint16_t *)ranking_record_character_ys_data)
/* turn rate of the drum by the wheel position in sixteenths, taken off turn_delay each frame no turn is under way; 0
   in the middle, where the buttons turn it */
extern const void *name_entry_turn_rates_data;
#define name_entry_turn_rates ((const uint8_t *)name_entry_turn_rates_data)
/* sound requested when a character is entered, by its place in the name (0-2), read by name_entry_choose */
extern const void *name_entry_place_sounds_data;
#define name_entry_place_sounds ((const uint8_t *)name_entry_place_sounds_data)
/* animation of the player's car on the certificate screen, by car model */
extern const void *certificate_car_animations_data;
#define certificate_car_animations ((const uint16_t *)certificate_car_animations_data)
/* palette of a car, by car model: the certificate's car, the ranking record's car and the passing cars */
extern const void *car_model_palettes_data;
#define car_model_palettes ((const uint16_t *)car_model_palettes_data)
/* animation of the two drivers standing by the car on the certificate screen, by car model */
extern const void *certificate_driver_animations_data;
#define certificate_driver_animations ((const uint16_t *)certificate_driver_animations_data)
/* palette of the two drivers on the certificate screen, by car model */
extern const void *certificate_driver_palettes_data;
#define certificate_driver_palettes ((const uint16_t *)certificate_driver_palettes_data)
/* animation of a car seen from its angles (a frame each), by car model: the ranking record's car and the passing
   cars */
extern const void *car_model_turn_animations_data;
#define car_model_turn_animations ((const uint16_t *)car_model_turn_animations_data)
/* palette a ranking record line takes, by the car model of the course's record */
extern const void *ranking_record_character_palettes_data;
#define ranking_record_character_palettes ((const uint16_t *)ranking_record_character_palettes_data)
/* animation of the scroll with the course's name under the ranking's title, by course */
extern const void *ranking_course_banner_animations_data;
#define ranking_course_banner_animations ((const uint16_t *)ranking_course_banner_animations_data)
/* palette of the scroll with the course's name on the ranking, by course */
extern const void *ranking_course_banner_palettes_data;
#define ranking_course_banner_palettes ((const uint16_t *)ranking_course_banner_palettes_data)
/* animation of the course's name on the certificate, by course */
extern const void *certificate_course_animations_data;
#define certificate_course_animations ((const uint16_t *)certificate_course_animations_data)
/* palette of the course's name on the certificate, by course */
extern const void *certificate_course_palettes_data;
#define certificate_course_palettes ((const uint16_t *)certificate_course_palettes_data)
/* code sent to the EVENT_CODE output when a game starts, one for each screen, indexed by screen index
   (game_mode_play) */
extern const void *game_start_c00074_bytes_data;
#define game_start_c00074_bytes ((const uint8_t *)game_start_c00074_bytes_data)
/* first of the two codes sent to the EVENT_CODE output when a game ends, indexed by screen index (game_mode_play) */
extern const void *game_end_c00074_bytes_data;
#define game_end_c00074_bytes ((const uint8_t *)game_end_c00074_bytes_data)
/* second code sent to the EVENT_CODE output when a game ends, right after the first, indexed by screen index */
extern const void *game_end_c00074_next_bytes_data;
#define game_end_c00074_next_bytes ((const uint8_t *)game_end_c00074_next_bytes_data)
/* animation of a sign on the route map, by kind: 0 C.P, 1 FINISH */
extern const void *route_map_sign_animations_data;
#define route_map_sign_animations ((const uint16_t *)route_map_sign_animations_data)
/* palette of a sign on the route map, by kind: 0 C.P, 1 FINISH */
extern const void *route_map_sign_palettes_data;
#define route_map_sign_palettes ((const uint16_t *)route_map_sign_palettes_data)
/* x of the FINISH sign from the route map's x, by goal (screen current_stage - 15), read by route_map_sign_update */
extern const void *route_map_goal_xs_data;
#define route_map_goal_xs ((const int16_t *)route_map_goal_xs_data)
/* x from the last leg's place to its FINISH sign, by first direction * 2 + the branch at the last fork */
extern const void *route_map_finish_x_offsets_data;
#define route_map_finish_x_offsets ((const uint16_t *)route_map_finish_x_offsets_data)
/* y from the last leg's place to its FINISH sign, by first direction * 2 + the branch at the last fork */
extern const void *route_map_finish_y_offsets_data;
#define route_map_finish_y_offsets ((const uint16_t *)route_map_finish_y_offsets_data)
/* by screen: the tilemap page numbers of the close-up route map, set by route_map_update */
extern const void *route_map_close_up_pages_data;
#define route_map_close_up_pages ((const uint32_t *)route_map_close_up_pages_data)
/* by screen: the tilemap page numbers of the routes' picture that the map zooms out from */
extern const void *route_map_routes_pages_data;
#define route_map_routes_pages ((const uint32_t *)route_map_routes_pages_data)
/* by screen: the second tilemap's page numbers for the world, set again once the map has zoomed out */
extern const void *route_map_world_pages_data;
#define route_map_world_pages ((const uint32_t *)route_map_world_pages_data)
/* x scroll the close-up route map starts at, by the first fork's direction */
extern const void *route_map_start_scroll_xs_data;
#define route_map_start_scroll_xs ((const uint16_t *)route_map_start_scroll_xs_data)
/* x scroll of the whole route map after the zoom out, by the first fork's direction; also used to work out the
   zoom's steps */
extern const void *route_map_whole_scroll_xs_data;
#define route_map_whole_scroll_xs ((const uint16_t *)route_map_whole_scroll_xs_data)
/* by screen: the palette entry of the sea on the route map, which route_map_update sets */
extern const void *route_map_sea_colour_addresses_data;
#define route_map_sea_colour_addresses ((const uint32_t *)route_map_sea_colour_addresses_data)
/* animation of the player's car on the route map and on the map after the race, by car model */
extern const void *route_map_car_animations_data;
#define route_map_car_animations ((const uint16_t *)route_map_car_animations_data)
/* palette of the player's car on the route map and on the map after the race, by car model */
extern const void *route_map_car_palettes_data;
#define route_map_car_palettes ((const uint16_t *)route_map_car_palettes_data)
/* x of a fork's legs on the map after the race, by the stage that ends at it (screen route_stages); the leg car's
   place is added to it */
extern const void *route_map_stage_xs_data;
#define route_map_stage_xs ((const uint16_t *)route_map_stage_xs_data)
/* y of a fork's legs on the map after the race, by the stage that ends at it (screen route_stages); the leg car's
   place is added to it */
extern const void *route_map_stage_ys_data;
#define route_map_stage_ys ((const uint16_t *)route_map_stage_ys_data)
/* by the first fork's direction: x added to the legs and their car on the map after the race; also the x of the
   west/east sign */
extern const void *route_map_direction_x_shifts_data;
#define route_map_direction_x_shifts ((const uint16_t *)route_map_direction_x_shifts_data)
/* animation of the red line of the leg from the first fork on, by the direction taken there */
extern const void *route_map_first_fork_leg_animations_data;
#define route_map_first_fork_leg_animations ((const uint16_t *)route_map_first_fork_leg_animations_data)
/* animation of the red line of legs 2-5, by first direction * 2 + the branch taken at the leg's fork */
extern const void *route_map_fork_leg_animations_data;
#define route_map_fork_leg_animations ((const uint16_t *)route_map_fork_leg_animations_data)
/* the LCD texts of a shrinking bar, 14 characters each, the seconds written over them; by (frames left in the second
   + 2) / 5 */
extern const void *entry_countdown_lcd_texts_data;
#define entry_countdown_lcd_texts ((const uint8_t *const *)entry_countdown_lcd_texts_data)
/* sound requested when a car goes by, by car model; read by passing_car_update and entry_traffic_car_drive */
extern const void *car_pass_sounds_data;
#define car_pass_sounds ((const uint8_t *)car_pass_sounds_data)
/* car model the turntable starts at, by the place of this screen's player (screen places); read by car_select_run */
extern const void *car_select_default_cars_data;
#define car_select_default_cars ((const uint8_t *)car_select_default_cars_data)
/* frame of a car on the turntable, by its angle from the front (4096 a turn) in steps of 64; read by
   turntable_car_show */
extern const void *turntable_car_frames_data;
#define turntable_car_frames ((const uint8_t *)turntable_car_frames_data)
/* what turn_delay counts down by each frame the turntable is still, by the wheel in 8 steps of 32; 0 never turns it */
extern const void *car_select_turn_delays_data;
#define car_select_turn_delays ((const uint8_t *)car_select_turn_delays_data)
/* transmission the wheel picks, by the wheel in 8 steps of 32: 0 automatic, 1 manual; read by car_select_run */
extern const void *car_select_wheel_transmissions_data;
#define car_select_wheel_transmissions ((const uint8_t *)car_select_wheel_transmissions_data)
/* palette of the caption of the car in front, by car model; read by car_caption_show */
extern const void *car_caption_palettes_data;
#define car_caption_palettes ((const uint16_t *)car_caption_palettes_data)
/* sound requested when a car is chosen on the car select, by car model */
extern const void *car_select_car_sounds_data;
#define car_select_car_sounds ((const uint8_t *)car_select_car_sounds_data)
/* palette lists queued in turn to cycle the AUTOMATIC panel's colours, one every two frames; closed by a NULL entry */
extern const void *automatic_panel_palette_lists_data;
#define automatic_panel_palette_lists ((const struct palette_block_list *const *)automatic_panel_palette_lists_data)
/* palette lists queued in turn to cycle the MANUAL panel's colours, one every two frames; closed by a NULL entry */
extern const void *manual_panel_palette_lists_data;
#define manual_panel_palette_lists ((const struct palette_block_list *const *)manual_panel_palette_lists_data)
/* frame of the gearbox caption, by car model; used by car_gears_caption_show and by the label of the manual panel */
extern const void *car_gears_caption_frames_data;
#define car_gears_caption_frames ((const uint8_t *)car_gears_caption_frames_data)
/* palette of the flag over a car another player has chosen, by car model */
extern const void *choice_flag_palettes_data;
#define choice_flag_palettes ((const uint16_t *)choice_flag_palettes_data)
/* animation of the number on a choice flag, by the player's car number (car_numbers) */
extern const void *choice_flag_number_animations_data;
#define choice_flag_number_animations ((const uint16_t *)choice_flag_number_animations_data)
/* blink pattern of the choice flags, 16 steps of two frames each: what flags_visible takes */
extern const void *car_select_entries_flag_blink_data;
#define car_select_entries_flag_blink ((const uint8_t *)car_select_entries_flag_blink_data)
/* the 6 characters car_select_entries_run writes on the LCD before the players' car numbers */
extern const void *entry_lcd_text_data;
#define entry_lcd_text ((const uint8_t *)entry_lcd_text_data)
/* by place in the race (0 first): added to a hit's impact before player_car_update picks the crash_entry with it */
extern const void *crash_place_offsets_data;
#define crash_place_offsets ((const uint16_t *)crash_place_offsets_data)
/* by car model: a car's weight; in player_car_update a hit's impact and push go by the other's weight over the own
   car's, and its speed change by the other's */
extern const void *car_weights_data;
#define car_weights ((const uint16_t *)car_weights_data)
/* by car model: its crash_physics record and crash table, loaded by player_car_load_crash_physics */
extern const void *car_crash_physics_data;
#define car_crash_physics ((const struct crash_physics *const *)car_crash_physics_data)
/* a list for each number of cars less one (list 0 in the demo), by place: the grid place, road_x in the low half and
   segment_remaining in the high; read by player_car_update */
extern const void *grid_road_place_lists_data;
#define grid_road_place_lists ((const uint32_t *const *)grid_road_place_lists_data)
/* a list for each number of cars less one (list 0 in the demo), by place: segments past segment 16 where the car
   starts; read by player_car_update */
extern const void *grid_segment_lists_data;
#define grid_segment_lists ((const uint16_t *const *)grid_segment_lists_data)
/* by car model: the animation of its body as it steers (first row of view heights), read by player_car_steer_frame */
extern const void *player_car_steer_animations_data;
#define player_car_steer_animations ((const uint16_t *)player_car_steer_animations_data)
/* by steering plus 64: the body's frame to turn toward, 0 full left, 4 straight on, 8 full right; read by
   player_car_steer_frame */
extern const void *steer_frames_by_steering_data;
#define steer_frames_by_steering ((const uint8_t *)steer_frames_by_steering_data)
/* by car model: the animation of its wheels spinning (first row of view heights), read by player_car_animate */
extern const void *player_car_wheelspin_animations_data;
#define player_car_wheelspin_animations ((const uint16_t *)player_car_wheelspin_animations_data)
/* by model * 16 plus the size of the slide: the skid animation with the wheel at 128 or more, read by
   player_car_animate */
extern const void *player_car_skid_animations_wheel_high_data;
#define player_car_skid_animations_wheel_high ((const uint16_t *)player_car_skid_animations_wheel_high_data)
/* by model * 16 plus the size of the slide: the skid animation with the wheel under 128, read by player_car_animate */
extern const void *player_car_skid_animations_wheel_low_data;
#define player_car_skid_animations_wheel_low ((const uint16_t *)player_car_skid_animations_wheel_low_data)
/* by car model: the palette of the screen's car, set by player_car_update at the race's set-up */
extern const void *player_car_palettes_data;
#define player_car_palettes ((const uint16_t *)player_car_palettes_data)
/* by car model: the animation player_car_update starts when the car reaches its stopping segment after the goal */
extern const void *player_car_arrival_animations_data;
#define player_car_arrival_animations ((const uint16_t *)player_car_arrival_animations_data)
/* by model * 2 + transmission: the brake pedal's value player_car_update holds once the time is up */
extern const void *player_car_time_up_brakes_data;
#define player_car_time_up_brakes ((const uint8_t *)player_car_time_up_brakes_data)
/* by place in the race (0 first): where the car drives to and stops after the goal, read by player_car_update */
extern const void *goal_stops_data;
#define goal_stops ((const struct goal_stop *const *)goal_stops_data)
/* first body sprite of each car model: race_car_draw counts the car's view from it, 3 sprite numbers a view; indexed
   by model */
extern const void *race_car_first_body_pieces_data;
#define race_car_first_body_pieces ((const uint16_t *)race_car_first_body_pieces_data)
/* first body animation of each car model: subtracted from the car's animation to index race_car_body_wheel_kinds */
extern const void *race_car_first_body_animations_data;
#define race_car_first_body_animations ((const uint16_t *)race_car_first_body_animations_data)
/* the driver's animation of the first view for each car model, the car's view added to it */
extern const void *race_car_driver_animations_data;
#define race_car_driver_animations ((const uint16_t *)race_car_driver_animations_data)
/* the passenger's animation of the first view for each car model, the car's view added to it */
extern const void *race_car_passenger_animations_data;
#define race_car_passenger_animations ((const uint16_t *)race_car_passenger_animations_data)
/* per car model, all ones when the seated driver is left out while the car's gesture is drawn (gesture_shown), else
   0 */
extern const void *race_car_driver_gesture_masks_data;
#define race_car_driver_gesture_masks ((const uint8_t *)race_car_driver_gesture_masks_data)
/* per car model, all ones when the seated passenger is left out while the car's gesture is drawn (gesture_shown),
   else 0 */
extern const void *race_car_passenger_gesture_masks_data;
#define race_car_passenger_gesture_masks ((const uint8_t *)race_car_passenger_gesture_masks_data)
/* sprite palette of the seated driver, by car model */
extern const void *race_car_driver_palettes_data;
#define race_car_driver_palettes ((const uint16_t *)race_car_driver_palettes_data)
/* sprite palette of the seated passenger, by car model */
extern const void *race_car_passenger_palettes_data;
#define race_car_passenger_palettes ((const uint16_t *)race_car_passenger_palettes_data)
/* number of frames of the driver's animation on the moving car, by car model */
extern const void *race_car_driver_frame_counts_data;
#define race_car_driver_frame_counts ((const uint8_t *)race_car_driver_frame_counts_data)
/* number of frames of the passenger's animation on the moving car, by car model */
extern const void *race_car_passenger_frame_counts_data;
#define race_car_passenger_frame_counts ((const uint8_t *)race_car_passenger_frame_counts_data)
/* per body animation from the model's first one: 0 a body without wheels (special_body, the occupants show), else
   driven; 2 lets model 6 swap its riders too */
extern const void *race_car_body_wheel_kinds_data;
#define race_car_body_wheel_kinds ((const uint8_t *)race_car_body_wheel_kinds_data)
/* sprite palette of each kind of spray at the wheels, indexed by the spray's kind */
extern const void *race_car_spray_palettes_data;
#define race_car_spray_palettes ((const uint16_t *)race_car_spray_palettes_data)
/* animation of each kind of spray for the car's spray 2, the first of its two sprays; indexed by kind */
extern const void *race_car_spray_2_animations_data;
#define race_car_spray_2_animations ((const uint16_t *)race_car_spray_2_animations_data)
/* animation of each kind of spray for the car's spray 1, the second of its two sprays; indexed by kind */
extern const void *race_car_spray_1_animations_data;
#define race_car_spray_1_animations ((const uint16_t *)race_car_spray_1_animations_data)
/* number of frames in the cycle of each kind of spray, indexed by kind */
extern const void *race_car_spray_frame_counts_data;
#define race_car_spray_frame_counts ((const uint8_t *)race_car_spray_frame_counts_data)
/* palette of the number tag over a car, indexed by car model */
extern const void *race_car_tag_palettes_data;
#define race_car_tag_palettes ((const uint16_t *)race_car_tag_palettes_data)
/* animation of the number tag over a car, indexed by the car number 0-7 */
extern const void *race_car_tag_animations_data;
#define race_car_tag_animations ((const uint16_t *)race_car_tag_animations_data)
/* starting value of each car's blink_counter by car number 0-7, so that the number tags do not all blink together */
extern const void *race_car_blink_starts_data;
#define race_car_blink_starts ((const uint8_t *)race_car_blink_starts_data)
/* blink pattern of a rival's number tag, indexed by the low 5 bits of blink_counter: 0 the tag is left out */
extern const void *race_car_tag_blink_data;
#define race_car_tag_blink ((const uint8_t *)race_car_tag_blink_data)
/* by car model: the tyre noise passed to set_tyre_noise when the brakes lock the wheels and while the car stops
   after the goal */
extern const void *car_skid_noises_data;
#define car_skid_noises ((const uint8_t *)car_skid_noises_data)
/* by the gas pedal's value: a signed factor that multiplies the gear's torque into the drive force, read by
   player_car_drive */
extern const void *gas_pedal_curve_data;
#define gas_pedal_curve ((const int8_t *)gas_pedal_curve_data)
/* by the brake pedal's value: the brake force before the model's brake_factor, read by player_car_drive */
extern const void *brake_pedal_curve_data;
#define brake_pedal_curve ((const uint8_t *)brake_pedal_curve_data)
/* by car model: its car_handling record, taken by player_car_load_gears */
extern const void *car_handlings_data;
#define car_handlings ((const struct car_handling *const *)car_handlings_data)
/* by model * 2 + transmission: the car's top gear and gear ratios, taken by player_car_load_gears */
extern const void *car_gear_lists_data;
#define car_gear_lists ((const struct gear_list *const *)car_gear_lists_data)
/* by model * 2 + transmission: the torque_point lists of its gears, taken by player_car_load_gears */
extern const void *car_torque_curves_data;
#define car_torque_curves ((const struct torque_point *const *)car_torque_curves_data)
/* by car model: the tyre noise player_car_off_road_shake passes to set_tyre_noise */
extern const void *car_model_off_road_noises_data;
#define car_model_off_road_noises ((const uint8_t *)car_model_off_road_noises_data)
/* by car model: the value player_car_off_road_shake gives the screen's wheel motor */
extern const void *car_model_off_road_shakes_data;
#define car_model_off_road_shakes ((const uint8_t *)car_model_off_road_shakes_data)
/* small car image of each car model for the checkpoint board: animation in the low half, palette in the high one */
extern const void *checkpoint_board_car_sprites_data;
#define checkpoint_board_car_sprites ((const uint32_t *)checkpoint_board_car_sprites_data)
/* animation of the car number shown in a checkpoint board row, indexed by car number 0-7 */
extern const void *checkpoint_board_number_animations_data;
#define checkpoint_board_number_animations ((const uint16_t *)checkpoint_board_number_animations_data)
/* animation of the gear indicator by the car's top gear: entry 0 is AUTO, for the automatic */
extern const void *gear_indicator_animations_data;
#define gear_indicator_animations ((const uint16_t *)gear_indicator_animations_data)
/* stage name drawn after the STAGE label, indexed by forks taken (route_stage_level): PRE-STAGE, 1 to 4, FINAL STAGE */
extern const void *stage_level_texts_data;
#define stage_level_texts ((const struct sprite_text_record *const *)stage_level_texts_data)
/* state lap_timer_update goes to on a checkpoint, indexed by the checkpoint 0-5: 2 shows the split a while, 3 (the
   goal) keeps the last lap's time */
extern const void *lap_timer_checkpoint_states_data;
#define lap_timer_checkpoint_states ((const uint8_t *)lap_timer_checkpoint_states_data)
/* characters of the dual port memory check line, closed by 0, flipped on the status line after each pass of the link
   board's memory test */
extern const void *check_dualport_ram_characters_data;
#define check_dualport_ram_characters ((const uint8_t *)check_dualport_ram_characters_data)
/* GOOD and BAD lines of the link board's chips IC17, IC23, IC11, IC10 and IC9, indexed by 2 * chip plus 1 when it
   failed (network_check_show_ics) */
extern const void *link_board_ic_texts_data;
#define link_board_ic_texts ((const struct text_layer_record *const *)link_board_ic_texts_data)
/* seconds added to the time left when the first car passes a fork, indexed by the stage the branch taken leads to
   (race_progress_update) */
extern const void *stage_start_times_data;
#define stage_start_times ((const uint8_t *)stage_start_times_data)
/* stage each branch leads to, indexed by stage * 2 + branch (0 left, 1 right); read by race_progress_update */
extern const void *fork_next_stages_data;
#define fork_next_stages ((const uint8_t *)fork_next_stages_data)
/* task frames the entry countdown starts with, indexed by the machines on the link (0 when stand alone); read by
   race_entries_update */
extern const void *entry_frames_by_machines_data;
#define entry_frames_by_machines ((const uint16_t *)entry_frames_by_machines_data)
/* sign of the pieces' x offsets and width scale, indexed by the flip bits (0, 2, 4, 6): -1 with flags bit 6; read by
   put_object_sprites */
extern const void *sprite_flip_x_signs_data;
#define sprite_flip_x_signs ((const uint32_t *)sprite_flip_x_signs_data)
/* sign of the pieces' y offsets and height scale, indexed by the flip bits (0, 2, 4, 6): -1 with flags bit 7; read
   by put_object_sprites */
extern const void *sprite_flip_y_signs_data;
#define sprite_flip_y_signs ((const uint32_t *)sprite_flip_y_signs_data)
/* sign of both piece offsets in draw mode 10, indexed by the flip bits (0, 2, 4, 6): -1 with flags bit 7; read by
   draw_object_smoothed */
extern const void *smoothed_flip_signs_data;
#define smoothed_flip_signs ((const uint32_t *)smoothed_flip_signs_data)
/* a byte for each segment from the window's start out: 1 it is projected, 0 it copies the one before; read by
   player_car_project_road */
extern const void *segment_projection_pattern_data;
#define segment_projection_pattern ((const uint8_t *)segment_projection_pattern_data)
/* the mixer's 40 settings at set-up, sent to a screen's mixer and copied to its mixer_values and mixer_defaults by
   init_mixer */
extern const void *mixer_register_defaults_data;
#define mixer_register_defaults ((const uint16_t *)mixer_register_defaults_data)
/* sprite drawing request sent at set-up by init_sprite_chip */
extern const void *sprite_control_mode_data;
#define sprite_control_mode (*(const uint8_t *)sprite_control_mode_data)
/* flip setting of the sprite drawing at set-up, its two low bits inverted when the screen is flipped */
extern const void *sprite_control_flip_data;
#define sprite_control_flip (*(const uint8_t *)sprite_control_flip_data)
/* four more sprite drawing settings sent at set-up, in order, by init_sprite_chip */
extern const void *sprite_control_rest_data;
#define sprite_control_rest ((const uint8_t *)sprite_control_rest_data)
/* the video control setting at start-up, set by init_video; a flipped screen adds a bit to it */
extern const void *video_control_default_data;
#define video_control_default (*(const uint16_t *)video_control_default_data)
/* the 71 video settings after the control one, sent and copied to video_registers by init_video */
extern const void *video_register_defaults_data;
#define video_register_defaults ((const uint16_t *)video_register_defaults_data)
/* the first five entries of the sprite list memory, copied by init_sprite_lists: clip, origin and jumps to each
   screen's list */
extern const void *sprite_ram_start_entries_data;
#define sprite_ram_start_entries ((const uint16_t *)sprite_ram_start_entries_data)
/* twelve tables of sixteen colours for indirect colour sprites, copied into sprite memory after
   indirect_colour_tables */
extern const void *last_colour_tables_data;
#define last_colour_tables ((const uint16_t *)last_colour_tables_data)
/* the engine sound sample of each car model, read by player_car_start_engine_sound */
extern const void *car_model_engine_samples_data;
#define car_model_engine_samples ((const uint8_t *)car_model_engine_samples_data)
/* one bit for each sound number: set for the sounds request_sound lets the demo play */
extern const void *demo_sounds_data;
#define demo_sounds ((const uint32_t *)demo_sounds_data)
/* one bit for each sound number: set for the sounds request_second_sound, which is unused, lets the demo play */
extern const void *demo_second_sounds_data;
#define demo_second_sounds ((const uint32_t *)demo_second_sounds_data)
/* by octant (bit 0 first difference negative, bit 1 second negative, bit 2 second larger): the angle added to the
   signed arctangent; read by vector_angle and vector_angles */
extern const void *octant_base_angles_data;
#define octant_base_angles ((const uint16_t *)octant_base_angles_data)
/* by octant: 1 or -1 (16 bits), the sign the arctangent takes before octant_base_angles is added; read by
   vector_angle and vector_angles */
extern const void *octant_angle_factors_data;
#define octant_angle_factors ((const uint16_t *)octant_angle_factors_data)
/* palette of the start gate's signal lights by the whole seconds left to the start, rounded up (0 the start); read
   by start_gate_update */
extern const void *start_gate_light_palettes_data;
#define start_gate_light_palettes ((const uint16_t *)start_gate_light_palettes_data)
/* frames added to a hit traffic car's picture to make it shake, indexed by its shake count (1-20); read by
   traffic_car_draw */
extern const void *traffic_shake_frame_offsets_data;
#define traffic_shake_frame_offsets ((const uint8_t *)traffic_shake_frame_offsets_data)
/* palette number of the road piece of a fork's other branch, one per stage, indexed by the stage being built; read
   by fork_branch_sprite */
extern const void *fork_branch_stage_palettes_data;
#define fork_branch_stage_palettes ((const uint16_t *)fork_branch_stage_palettes_data)
/* x offset of a gesturing rider from the seat's place, indexed by rider (model, or model + 8 for the passenger),
   scaled with the car */
extern const void *rider_gesture_x_offsets_data;
#define rider_gesture_x_offsets ((const uint16_t *)rider_gesture_x_offsets_data)
/* y offset of a gesturing rider from the seat's place, indexed by rider (model, or model + 8 for the passenger),
   scaled with the car */
extern const void *rider_gesture_y_offsets_data;
#define rider_gesture_y_offsets ((const uint16_t *)rider_gesture_y_offsets_data)
/* indexed by the state of the screen's car object: all ones in the states where a rider's gesture may show, else 0 */
extern const void *rider_gesture_car_states_data;
#define rider_gesture_car_states ((const uint8_t *)rider_gesture_car_states_data)
/* indexed by the view a car is drawn from, mirrored views after the others: all ones where a rider's gesture can be
   seen, else 0 */
extern const void *rider_gesture_views_data;
#define rider_gesture_views ((const uint8_t *)rider_gesture_views_data)
/* animation each occupant shows while the car has a body without wheels, indexed by model (driver) or model + 8
   (passenger) */
extern const void *race_car_occupant_animations_data;
#define race_car_occupant_animations ((const uint16_t *)race_car_occupant_animations_data)
/* palette of each person of the cars, indexed by model (driver) or model + 8 (passenger): for the occupants and the
   gestures */
extern const void *race_car_rider_palettes_data;
#define race_car_rider_palettes ((const uint16_t *)race_car_rider_palettes_data)
/* gesture animation of each rider, indexed by model (driver) or model + 8 (passenger); 0 the rider has none */
extern const void *rider_gesture_animations_data;
#define rider_gesture_animations ((const uint16_t *)rider_gesture_animations_data)
/* how much fork_camera_update raises or lowers the view's pitch lift each frame before a fork, by car model */
extern const void *fork_camera_lift_steps_data;
#define fork_camera_lift_steps ((const uint16_t *)fork_camera_lift_steps_data)
/* how much fork_camera_update shifts the view's lift each frame while raising or lowering it at a fork, by car model */
extern const void *fork_camera_tilt_steps_data;
#define fork_camera_tilt_steps ((const uint16_t *)fork_camera_tilt_steps_data)
/* by the screen's place: 8 times this many passes are added to a repeat of the goal scene's script (command 5 of
   goal_actor_run) */
extern const void *goal_actor_place_waits_data;
#define goal_actor_place_waits ((const uint8_t *)goal_actor_place_waits_data)
/* list of actors (handler and script) of each ending, indexed by model * 2, plus 1 when the car did not come first */
extern const void *ending_actor_lists_data;
#define ending_actor_lists ((const struct object_start_list *const *)ending_actor_lists_data)
/* number of actors in unfinished_ending_actors */
extern const void *unfinished_ending_actor_count_data;
#define unfinished_ending_actor_count (*(const uint32_t *)unfinished_ending_actor_count_data)
/* the road's page numbers, four to a page word: five words, by the road's scroll, for each page set 3-5;
   road_surface_start copies them into page_table */
extern const void *road_surface_page_words_data;
#define road_surface_page_words ((const uint8_t *)road_surface_page_words_data)
/* by screen: the list of tile pages of the background's lower animation, queued by
   race_background_start_lower_animation */
extern const void *background_lower_animation_tile_pages_data;
#define background_lower_animation_tile_pages ((const struct tile_page_entry *const *)background_lower_animation_tile_pages_data)
/* eight lower page words of the background's lower animation, by step: the two screens' four alternate; written by
   race_background_lower_animation_cycle */
extern const void *background_lower_animation_page_pairs_data;
#define background_lower_animation_page_pairs ((const uint16_t *)background_lower_animation_page_pairs_data)
/* by animation times 2 plus screen: the list of tile pages of an upper animation of the background, queued by
   race_background_start_upper_animation */
extern const void *background_upper_animation_tile_pages_data;
#define background_upper_animation_tile_pages ((const struct tile_page_entry *const *)background_upper_animation_tile_pages_data)
/* six upper page words of the background's upper animations, by step: the two screens' three alternate; written by
   race_background_upper_animation_cycle */
extern const void *background_upper_animation_page_pairs_data;
#define background_upper_animation_page_pairs ((const uint16_t *)background_upper_animation_page_pairs_data)
/* by screen: the background_registers record set_up_background writes that screen's two layers through */
extern const void *background_register_lists_data;
#define background_register_lists ((const struct background_registers *const *)background_register_lists_data)
/* by first stage: the background the race starts with, read by race_background_update; stage 0 is not looked up and
   has none */
extern const void *stage_backgrounds_data;
#define stage_backgrounds ((const uint8_t *)stage_backgrounds_data)
/* by background: the tile bank race_background_update sets for the background's layer when it changes to it */
extern const void *background_tile_banks_data;
#define background_tile_banks ((const uint8_t *)background_tile_banks_data)
/* by first stage: the tile bank race_background_update sets for the background's layer at the start */
extern const void *stage_tile_banks_data;
#define stage_tile_banks ((const uint8_t *)stage_tile_banks_data)
/* by stage, 31 on after a change within the stage: the objects of the scenery that race_background_start_objects
   starts */
extern const void *stage_background_object_lists_data;
#define stage_background_object_lists ((const struct object_start_list *const *)stage_background_object_lists_data)
/* by mouth shape, the two LCD custom characters of the DJ's face, read by lcd_update; entry 0 is the closed mouth */
extern const void *dj_face_characters_data;
#define dj_face_characters ((const uint16_t *)dj_face_characters_data)
/* the LCDs' start sequence, one value per timer interrupt, indexed by lcd_init_step counting down from 44 */
extern const void *lcd_restart_nibbles_data;
#define lcd_restart_nibbles ((const uint8_t *)lcd_restart_nibbles_data)
/* bars of 14 characters for the LCD countdown, indexed by (frames left in the second + 2) / 5; read by
   lcd_race_info_update */
extern const void *lcd_countdown_bars_data;
#define lcd_countdown_bars ((const uint8_t *const *)lcd_countdown_bars_data)
/* the LCD's 14 characters of the Time page label, written by lcd_race_info_time_page from the third cell */
extern const void *lcd_time_label_data;
#define lcd_time_label ((const uint8_t *)lcd_time_label_data)
/* the LCD's 14 characters of the Order page label, written before the car numbers in race order */
extern const void *lcd_order_label_data;
#define lcd_order_label ((const uint8_t *)lcd_order_label_data)
/* the LCD's 14 characters of the Speed page label, written by lcd_race_info_update */
extern const void *lcd_speed_label_data;
#define lcd_speed_label ((const uint8_t *)lcd_speed_label_data)
/* the LCD's 14 characters of the Max. speed page label, written by lcd_race_info_update */
extern const void *lcd_maximum_label_data;
#define lcd_maximum_label ((const uint8_t *)lcd_maximum_label_data)
/* the LCD's 14 characters of the Ave. speed page label, written by lcd_race_info_average_page */
extern const void *lcd_average_label_data;
#define lcd_average_label ((const uint8_t *)lcd_average_label_data)
/* the LCD's 14 characters shown when the car reaches the goal, written by lcd_race_info_finish */
extern const void *lcd_finish_label_data;
#define lcd_finish_label ((const uint8_t *)lcd_finish_label_data)
/* radio song each car model starts the race with (0-9, a number in radio_songs), indexed by car model
   (car_radio_start) */
extern const void *car_model_songs_data;
#define car_model_songs ((const uint8_t *)car_model_songs_data)
/* sound requested for the radio station on each stage, indexed by screen route_stage (car_radio_update) */
extern const void *route_stage_radio_sounds_data;
#define route_stage_radio_sounds ((const uint8_t *)route_stage_radio_sounds_data)
/* eight colours a song title cycles through on the screen, one every 2 frames (song_title_show) */
extern const void *song_title_colours_data;
#define song_title_colours ((const uint16_t *)song_title_colours_data)
/* DJ message queued after a fork, indexed by screen current_stage_level (car_radio_update) */
extern const void *stage_level_radio_messages_data;
#define stage_level_radio_messages ((const uint8_t *)stage_level_radio_messages_data)
/* fourteen lists of DJ remark routines, each closed by 0; car_radio_talk picks one at random and runs a routine of
   it at a time */
extern const void *dj_remark_lists_data;
#define dj_remark_lists ((const uint32_t *const *)dj_remark_lists_data)
/* animation of the driver of a title car, indexed by car model (title_car_driver_update) */
extern const void *title_driver_animations_data;
#define title_driver_animations ((const uint16_t *)title_driver_animations_data)
/* animation of the passenger of a title car, indexed by car model (title_car_passenger_update) */
extern const void *title_passenger_animations_data;
#define title_passenger_animations ((const uint16_t *)title_passenger_animations_data)
/* palette of the driver of a title car, indexed by car model (title_car_driver_update) */
extern const void *title_driver_palettes_data;
#define title_driver_palettes ((const uint16_t *)title_driver_palettes_data)
/* palette of the passenger of a title car, indexed by car model (title_car_passenger_update) */
extern const void *title_passenger_palettes_data;
#define title_passenger_palettes ((const uint16_t *)title_passenger_palettes_data)
/* width and height scale of a title car's driver and passenger (256 full size), indexed by car model
   (title_rider_draw) */
extern const void *title_rider_scales_data;
#define title_rider_scales ((const uint16_t *)title_rider_scales_data)
/* pixels from a title car's x to its driver, indexed by car model (title_car_driver_update) */
extern const void *title_driver_x_offsets_data;
#define title_driver_x_offsets ((const uint16_t *)title_driver_x_offsets_data)
/* pixels from a title car's y to its driver, indexed by car model (title_car_driver_update) */
extern const void *title_driver_y_offsets_data;
#define title_driver_y_offsets ((const uint16_t *)title_driver_y_offsets_data)
/* pixels from a title car's x to its passenger, indexed by car model (title_car_passenger_update) */
extern const void *title_passenger_x_offsets_data;
#define title_passenger_x_offsets ((const uint16_t *)title_passenger_x_offsets_data)
/* pixels from a title car's y to its passenger, indexed by car model (title_car_passenger_update) */
extern const void *title_passenger_y_offsets_data;
#define title_passenger_y_offsets ((const uint16_t *)title_passenger_y_offsets_data)
/* animation of the little car that crosses the coin prompt, indexed by car 0-7 (coin_prompt_car_drive) */
extern const void *coin_prompt_car_animations_data;
#define coin_prompt_car_animations ((const uint16_t *)coin_prompt_car_animations_data)
/* palette of the little car of the coin prompt, less the 4 coin_prompt_car_drive adds; indexed by car_colour */
extern const void *coin_prompt_car_palettes_data;
#define coin_prompt_car_palettes ((const uint16_t *)coin_prompt_car_palettes_data)
/* animation of the coin prompt's message, indexed by message: 0 INSERT COIN(S), 1 with coins already in
   (coin_prompt_message_update) */
extern const void *coin_prompt_message_animations_data;
#define coin_prompt_message_animations ((const uint16_t *)coin_prompt_message_animations_data)
/* palette of the coin prompt's message, indexed by the round's car colour (coin_prompt_message_update) */
extern const void *coin_prompt_message_palettes_data;
#define coin_prompt_message_palettes ((const uint16_t *)coin_prompt_message_palettes_data)
/* text scrolled on the LCD for each prompt message: 0 Insert Coin(s), 1 Insert More Coin(s), 2 Turn the Ignition Key
   (coin_prompt_update) */
extern const void *coin_prompt_lcd_texts_data;
#define coin_prompt_lcd_texts ((const uint8_t *const *)coin_prompt_lcd_texts_data)
/* font character of each digit 0-9, used for the number of credits (credit_display_update) */
extern const void *credit_digit_characters_data;
#define credit_digit_characters ((const uint8_t *)credit_digit_characters_data)
/* animation of a digit of the credits line by digit_kind: 0 the font, 1 coins in, 2 coins a credit costs
   (credit_display_digit) */
extern const void *credit_display_animations_data;
#define credit_display_animations ((const uint16_t *)credit_display_animations_data)
/* palette of a digit of the credits line by digit_kind: 0 credits, 1 coins in, 2 coins a credit costs
   (credit_display_digit) */
extern const void *credit_display_palettes_data;
#define credit_display_palettes ((const uint16_t *)credit_display_palettes_data)
/* where each screen's view starts along the title cars' strip, indexed by screen car_number; taken off a car's
   position to give its x */
extern const void *title_car_screen_offsets_data;
#define title_car_screen_offsets ((const uint16_t *)title_car_screen_offsets_data)
/* animation of each of the eight car models as drawn on the title (title_car_drive, title_logo_car_update) */
extern const void *title_car_animations_data;
#define title_car_animations ((const uint16_t *)title_car_animations_data)
/* palette of the small cars that race across the logo, indexed by car model 0-7 (title_logo_car_update) */
extern const void *title_logo_car_palettes_data;
#define title_logo_car_palettes ((const uint16_t *)title_logo_car_palettes_data)
/* texts of the unused kanji viewer, by the number typed; 16-bit character codes, 0 ends a line and a negative one
   the text */
extern const void *kanji_texts_data;
#define kanji_texts ((const int16_t *const *)kanji_texts_data)
/* characters 0-3 of the LCD line shown in test mode, LCD status OK!, written to both screens by test_mode_start */
extern const void *test_mode_lcd_text_data;
#define test_mode_lcd_text (*(const uint32_t *)test_mode_lcd_text_data)
/* characters 4-7 of the test mode's LCD line, written to both screens by test_mode_start */
extern const void *test_mode_lcd_text_4_to_7_data;
#define test_mode_lcd_text_4_to_7 (*(const uint32_t *)test_mode_lcd_text_4_to_7_data)
/* characters 8-11 of the test mode's LCD line, written to both screens by test_mode_start */
extern const void *test_mode_lcd_text_8_to_11_data;
#define test_mode_lcd_text_8_to_11 (*(const uint32_t *)test_mode_lcd_text_8_to_11_data)
/* characters 12-15 of the test mode's LCD line, written to both screens by test_mode_start */
extern const void *test_mode_lcd_text_12_to_15_data;
#define test_mode_lcd_text_12_to_15 (*(const uint32_t *)test_mode_lcd_text_12_to_15_data)
/* the menu's heading line by test_mode_flags bit 0: 0 INDIVIDUAL, 1 CONTINUE */
extern const void *test_mode_menu_headings_data;
#define test_mode_menu_headings ((const struct test_mode_text_line *const *)test_mode_menu_headings_data)
/* cell of the menu cursor for each of its 13 items (0 the heading, 12 EXIT), indexed by test_mode_cursor */
extern const void *test_mode_menu_cursor_cells_data;
#define test_mode_menu_cursor_cells ((struct text_cell *const *)test_mode_menu_cursor_cells_data)
/* cursor cell of ADJUST (0) and CANCEL (1) on the volume adjustment page, by test_mode_page_cursor */
extern const void *volume_adjustment_cursor_cells_data;
#define volume_adjustment_cursor_cells ((struct text_cell *const *)volume_adjustment_cursor_cells_data)
/* cursor cell of CANCEL, where the volume adjustment page starts the cursor */
extern const void *volume_adjustment_cancel_cell_data;
#define volume_adjustment_cancel_cell (*(struct text_cell *const *)volume_adjustment_cancel_cell_data)
/* cursor cell of each of the output test's eleven items (ten outputs, then EXIT), by test_mode_page_cursor */
extern const void *output_test_cursor_cells_data;
#define output_test_cursor_cells ((struct text_cell *const *)output_test_cursor_cells_data)
/* cursor cell of EXIT, where the output test starts the cursor */
extern const void *output_test_exit_cell_data;
#define output_test_exit_cell (*(struct text_cell *const *)output_test_exit_cell_data)
/* cursor cell of the sound test's items (monitor A, monitor B, EXIT), by test_mode_page_cursor */
extern const void *sound_test_cursor_cells_data;
#define sound_test_cursor_cells ((struct text_cell *const *)sound_test_cursor_cells_data)
/* cursor cell of EXIT, where the sound test starts the cursor */
extern const void *sound_test_exit_cell_data;
#define sound_test_exit_cell (*(struct text_cell *const *)sound_test_exit_cell_data)
/* the sound requests the sound test plays, by sound number, closed by 0 */
extern const void *sound_test_codes_data;
#define sound_test_codes ((const uint8_t *)sound_test_codes_data)
/* cursor cell of each of the game assignments' ten items (EXIT last), by test_mode_page_cursor */
extern const void *game_assignments_cursor_cells_data;
#define game_assignments_cursor_cells ((struct text_cell *const *)game_assignments_cursor_cells_data)
/* cursor cell of EXIT, where the game assignments page starts the cursor */
extern const void *game_assignments_exit_cell_data;
#define game_assignments_exit_cell (*(struct text_cell *const *)game_assignments_exit_cell_data)
/* text of the steering wheel reaction setting, 0 off, 1 on */
extern const void *steering_wheel_reaction_texts_data;
#define steering_wheel_reaction_texts ((const struct test_mode_text_line *const *)steering_wheel_reaction_texts_data)
/* text of the advertise sound setting, 0 off, 1 on */
extern const void *advertise_sound_texts_data;
#define advertise_sound_texts ((const struct test_mode_text_line *const *)advertise_sound_texts_data)
/* places in the saved settings of the game settings compared with the backup at EXIT, closed by 0 */
extern const void *game_assignments_setting_places_data;
#define game_assignments_setting_places ((const uint8_t *)game_assignments_setting_places_data)
/* cursor cell of COIN/CREDIT SETTING, MANUAL SETTING and EXIT, by test_mode_page_cursor */
extern const void *coin_assignments_cursor_cells_data;
#define coin_assignments_cursor_cells ((struct text_cell *const *)coin_assignments_cursor_cells_data)
/* cursor cell of the manual coin setting's lines: coin to credit, bonus adder, multiplier, EXIT */
extern const void *coin_manual_cursor_cells_data;
#define coin_manual_cursor_cells ((struct text_cell *const *)coin_manual_cursor_cells_data)
/* cursor cell of EXIT, where the manual coin setting page starts the cursor */
extern const void *coin_manual_exit_cell_data;
#define coin_manual_exit_cell (*(struct text_cell *const *)coin_manual_exit_cell_data)
/* by coin_setting, pairs of coins and credits (up to five), ended by 0, or by a negative byte and a text closed by 0 */
extern const void *coin_setting_descriptions_data;
#define coin_setting_descriptions ((const uint8_t *const *)coin_setting_descriptions_data)
/* places in the saved settings of the coin settings compared with the backup at EXIT, closed by 0 */
extern const void *coin_assignments_setting_places_data;
#define coin_assignments_setting_places ((const uint8_t *)coin_assignments_setting_places_data)
/* cursor cell of COMMUNICATION, PRIVILEGE MODE, CABINET ID and EXIT, by test_mode_page_cursor */
extern const void *network_assignments_cursor_cells_data;
#define network_assignments_cursor_cells ((struct text_cell *const *)network_assignments_cursor_cells_data)
/* cursor cell of EXIT, where the network assignments page starts the cursor */
extern const void *network_assignments_exit_cell_data;
#define network_assignments_exit_cell (*(struct text_cell *const *)network_assignments_exit_cell_data)
/* text of the communication setting by stand_alone: 0 network, 1 stand-alone */
extern const void *communication_texts_data;
#define communication_texts ((const struct test_mode_text_line *const *)communication_texts_data)
/* text of the privilege mode by test_mode_privilege_mode: 0 slave, 1 master */
extern const void *privilege_mode_texts_data;
#define privilege_mode_texts ((const struct test_mode_text_line *const *)privilege_mode_texts_data)
/* places in the saved settings of the network settings compared with the backup at EXIT, closed by 0 */
extern const void *network_assignments_setting_places_data;
#define network_assignments_setting_places ((const uint8_t *)network_assignments_setting_places_data)
/* cursor cell of YES (0) and NO (1) on the backup data clear page */
extern const void *backup_data_clear_cursor_cells_data;
#define backup_data_clear_cursor_cells ((struct text_cell *const *)backup_data_clear_cursor_cells_data)
/* cursor cell of NO, where the backup data clear page starts the cursor */
extern const void *backup_data_clear_no_cell_data;
#define backup_data_clear_no_cell (*(struct text_cell *const *)backup_data_clear_no_cell_data)
/* size in bytes of test_mode_palettes_1 */
extern const void *test_mode_palettes_1_bytes_data;
#define test_mode_palettes_1_bytes (*(const uint16_t *)test_mode_palettes_1_bytes_data)
/* test mode text palettes of screen 1, copied by test_mode_set_up_colours */
extern const void *test_mode_palettes_1_data;
#define test_mode_palettes_1 ((const uint16_t *)test_mode_palettes_1_data)
/* size in bytes of test_mode_palettes_2 */
extern const void *test_mode_palettes_2_bytes_data;
#define test_mode_palettes_2_bytes (*(const uint16_t *)test_mode_palettes_2_bytes_data)
/* test mode text palettes of screen 2, copied by test_mode_set_up_colours */
extern const void *test_mode_palettes_2_data;
#define test_mode_palettes_2 ((const uint16_t *)test_mode_palettes_2_data)
/* one list per stage of the records that start objects along its road, indexed by the stage being built; walked by
   road_object_stream_read */
extern const void *road_object_streams_data;
#define road_object_streams ((const struct road_object_stream_entry *const *)road_object_streams_data)
/* the list of traffic to start along each stage's road, indexed by stage; read by traffic_spawner_update */
extern const void *stage_road_object_lists_data;
#define stage_road_object_lists ((const struct traffic_spawn_entry *const *)stage_road_object_lists_data)
/* by background: its list of colour blocks, queued by race_background_update and ranking_background_load */
extern const void *background_palettes_data;
#define background_palettes ((const struct palette_block_list *const *)background_palettes_data)
/* by the new background: the palette fades race_background_update starts when the view has turned the old background
   off the screen */
extern const void *background_leaving_fades_data;
#define background_leaving_fades ((const struct palette_fade_list *const *)background_leaving_fades_data)
/* by background: the palette fades of its colours, started by race_background_update (race_background_fade_palettes)
   and ranking_background_load */
extern const void *background_palette_fades_data;
#define background_palette_fades ((const struct palette_fade_list *const *)background_palette_fades_data)
/* by first stage: the road's fade list and colour blocks, read by road_surface_start */
extern const void *stage_road_palettes_data;
#define stage_road_palettes ((const struct stage_road_palette_record *const *)stage_road_palettes_data)
/* by the new background: the road's fade list and the fades to start at a change, read by race_background_update;
   NULL for none */
extern const void *background_road_palettes_data;
#define background_road_palettes ((const struct road_palette_record *const *)background_road_palettes_data)
/* palette blocks of the scenes, indexed by screen route_stage (queue_stage_load) or through
   attract_car_scene_palettes (car presentation) */
extern const void *scene_palettes_data;
#define scene_palettes ((const struct palette_block *const *)scene_palettes_data)
/* palette block of the car select, queued by car_select_run and by game_mode_play */
extern const void *car_select_palette_data;
#define car_select_palette (*(const struct palette_block *const *)car_select_palette_data)
/* palette block of the ranking screen, queued by game_mode_ranking */
extern const void *ranking_palette_data;
#define ranking_palette (*(const struct palette_block *const *)ranking_palette_data)
/* palette block of the route map, queued by game_mode_play before the map fades in */
extern const void *route_map_palette_data;
#define route_map_palette (*(const struct palette_block *const *)route_map_palette_data)
/* palette block of the title, queued by game_mode_title and by the set-up of the demo race (game_mode_play) */
extern const void *title_palette_data;
#define title_palette (*(const struct palette_block *const *)title_palette_data)
/* the route map's palette block, queued by route_map_update as it starts */
extern const void *route_map_background_palette_data;
#define route_map_background_palette (*(const struct palette_block *const *)route_map_background_palette_data)
/* by first stage: the road's page set at the start, read by road_surface_start */
extern const void *stage_road_page_sets_data;
#define stage_road_page_sets ((const uint8_t *)stage_road_page_sets_data)
/* the period int_vector_40 starts timer 0 with at each vertical blank, for the LCD's output */
extern const void *vblank_timer_period_data;
#define vblank_timer_period (*(const uint16_t *)vblank_timer_period_data)
/* the period int_vector_43 starts timer 0 again with, until the frame's LCD steps run out */
extern const void *lcd_timer_period_data;
#define lcd_timer_period (*(const uint16_t *)lcd_timer_period_data)
/* each screen's counter of vertical blanks, indexed by the screen; int_vector_40 adds one to the running task's */
extern const void *screen_vblank_counters_data;
#define screen_vblank_counters ((uint8_t *const *)screen_vblank_counters_data)
/* sine by angle, 4096 a turn, with 16384 as 1; read by the road's projection and by what turns or circles */
extern const void *sine_table_data;
#define sine_table ((const int16_t *)sine_table_data)
/* cosine by angle, 4096 a turn, with 16384 as 1 */
extern const void *cosine_table_data;
#define cosine_table ((const int16_t *)cosine_table_data)
/* by the smaller side * 1024 / the larger: the angle of that slope, 0-512 (4096 a turn); read by vector_angle and
   vector_angles */
extern const void *arctangents_data;
#define arctangents ((const uint16_t *)arctangents_data)
/* 128 characters of 8 rows, one bit a pixel; only the unused load_shadowed_text_font reads it */
extern const void *one_bit_font_data;
#define one_bit_font ((const uint8_t *)one_bit_font_data)
/* the text layer's 384 characters of 8x8 pixels, copied into the video memory by load_text_font */
extern const void *text_font_data;
#define text_font ((const uint16_t *)text_font_data)
/* 288 tables of sixteen colours for indirect colour sprites, copied into sprite memory at boot */
extern const void *indirect_colour_tables_data;
#define indirect_colour_tables ((const uint16_t *)indirect_colour_tables_data)
/* by background: its list of nine tile pages; the race's start loads entries 4-7, a change all nine,
   ranking_background_load entries 4-7 */
extern const void *background_tile_page_lists_data;
#define background_tile_page_lists ((const struct tile_page_entry *const *)background_tile_page_lists_data)
/* fifteen 32-byte pixel blocks of one colour each, copied into sprite memory at boot */
extern const void *solid_colour_blocks_data;
#define solid_colour_blocks ((const uint16_t *)solid_colour_blocks_data)
/* first two words of a text sprite's list entry: the draw command and the source size */
extern const void *text_sprite_words_0_1_data;
#define text_sprite_words_0_1 (*(const uint32_t *)text_sprite_words_0_1_data)
/* height and width of a text sprite's entry; the screen's bit is added to the width */
extern const void *text_sprite_size_data;
#define text_sprite_size (*(const uint32_t *)text_sprite_size_data)
/* sprite image of character 0 of the sprite text font; each next character is 8 further on */
extern const void *text_sprite_font_data;
#define text_sprite_font (*(const uint16_t *)text_sprite_font_data)
/* palette bits added to the attribute of every string drawn in sprites */
extern const void *text_sprite_palette_data;
#define text_sprite_palette (*(const uint16_t *)text_sprite_palette_data)
/* per car model, its table of places: for each view of the car those of the driver, the passenger and the two sprays */
extern const void *race_car_rider_places_data;
#define race_car_rider_places ((const struct car_part_place *const *)race_car_rider_places_data)
/* by depth in the view: the scale there, 4096 for 1; read by player_car_project_road and race_car_draw */
extern const void *perspective_scales_data;
#define perspective_scales ((const uint16_t *)perspective_scales_data)
/* by depth in the view: the sprite depth layer of what stands there; read by player_car_project_road and
   race_car_draw */
extern const void *depth_layers_by_depth_data;
#define depth_layers_by_depth ((const uint16_t *)depth_layers_by_depth_data)
/* eight 4-bit pixels for each value of a byte, a set bit giving pen 1; kanji_text_viewer_draw_quarter draws the
   font's rows with it */
extern const void *kanji_row_pixels_data;
#define kanji_row_pixels ((const uint32_t *)kanji_row_pixels_data)
/* the 16x16 one-bit characters of the unused kanji viewer, 32 bytes each: four 8x8 quarters */
extern const void *kanji_font_data;
#define kanji_font ((const uint8_t *)kanji_font_data)

/* the devices by their numbers: a place in one is DEVICE_PLACE(DEVICE, offset), read and written through
   device_read8_at(place)... (devices/layer.h); what each is, and its size, is the layer's back-end's */
enum device
{
	NO_DEVICE,
	SPRITE_CONTROLLER,
	PALETTE_1,
	PALETTE_2,
	MIXER_1,
	MIXER_2,
	LINK_MEMORY,
	LINK_REGISTERS,
	IO_CHIP_1,
	IO_CHIP_2,
	INTERRUPT_CONTROLLER,
	RANDOM_NUMBERS,
	UNMAPPED_E00000,
	UNMAPPED_E80000,
	TILE_PAGES,
	TILE_PAGES_HIGH,
	DEVICE_COUNT
};

/* the devices' registers, each its place in its device: device_read8(NAME), device_write8(NAME, value)..., and
   register_place(NAME) where the code works a place out from one */
enum device_register
{
	NO_REGISTER,
	SPRITE_RENDER_REQUEST = DEVICE_PLACE(SPRITE_CONTROLLER, 0x00u),
	BACKGROUND_COLOUR_1 = DEVICE_PLACE(PALETTE_1, 0x9C00u),
	MIXER_1_OFFSET_0_RED = DEVICE_PLACE(MIXER_1, 0x40u),
	MIXER_1_OFFSET_0_BLUE = DEVICE_PLACE(MIXER_1, 0x44u),
	MIXER_1_OFFSET_1_GREEN = DEVICE_PLACE(MIXER_1, 0x48u),
	BACKGROUND_COLOUR_2 = DEVICE_PLACE(PALETTE_2, 0x9C00u),
	MIXER_2_OFFSET_0_RED = DEVICE_PLACE(MIXER_2, 0x40u),
	MIXER_2_OFFSET_0_BLUE = DEVICE_PLACE(MIXER_2, 0x44u),
	MIXER_2_OFFSET_1_GREEN = DEVICE_PLACE(MIXER_2, 0x48u),
	LINK_ISDN_RECORDS_READY = DEVICE_PLACE(LINK_MEMORY, 0x6E1u),
	LINK_BOARD_ON = DEVICE_PLACE(LINK_REGISTERS, 0x00u),
	LINK_BOARD_FLAGS = DEVICE_PLACE(LINK_REGISTERS, 0x02u),
	IO_1_PORT_A = DEVICE_PLACE(IO_CHIP_1, 0x00u),
	IO_1_PORT_D = DEVICE_PLACE(IO_CHIP_1, 0x06u),
	IO_1_PORT_E = DEVICE_PLACE(IO_CHIP_1, 0x08u),
	IO_1_PORT_F = DEVICE_PLACE(IO_CHIP_1, 0x0Au),
	IO_1_PORT_G = DEVICE_PLACE(IO_CHIP_1, 0x0Cu),
	IO_1_PORT_H = DEVICE_PLACE(IO_CHIP_1, 0x0Eu),
	IO_1_CNT = DEVICE_PLACE(IO_CHIP_1, 0x1Cu),
	IO_1_DIRECTION = DEVICE_PLACE(IO_CHIP_1, 0x1Eu),
	ANALOG_INPUTS = DEVICE_PLACE(IO_CHIP_1, 0x50u),
	ANALOG_BANK = DEVICE_PLACE(IO_CHIP_1, 0x60u),
	EVENT_CODE = DEVICE_PLACE(IO_CHIP_1, 0x74u),
	IO_2_PORT_A = DEVICE_PLACE(IO_CHIP_2, 0x00u),
	IO_2_PORT_D = DEVICE_PLACE(IO_CHIP_2, 0x06u),
	IO_2_PORT_E = DEVICE_PLACE(IO_CHIP_2, 0x08u),
	IO_2_PORT_F = DEVICE_PLACE(IO_CHIP_2, 0x0Au),
	IO_2_PORT_G = DEVICE_PLACE(IO_CHIP_2, 0x0Cu),
	IO_2_PORT_H = DEVICE_PLACE(IO_CHIP_2, 0x0Eu),
	IO_2_CNT = DEVICE_PLACE(IO_CHIP_2, 0x1Cu),
	IO_2_DIRECTION = DEVICE_PLACE(IO_CHIP_2, 0x1Eu),
	IRQ_REGISTER_5 = DEVICE_PLACE(INTERRUPT_CONTROLLER, 0x05u),
	IRQ_ACKNOWLEDGE = DEVICE_PLACE(INTERRUPT_CONTROLLER, 0x07u),
	IRQ_TIMER_0 = DEVICE_PLACE(INTERRUPT_CONTROLLER, 0x08u),
	IRQ_TIMER_1 = DEVICE_PLACE(INTERRUPT_CONTROLLER, 0x0Au),
	RANDOM_NUMBER = DEVICE_PLACE(RANDOM_NUMBERS, 0x00u)
};

/* the board's memories the code uses as plain memory (the video RAM, the sprite RAM, the RAM the
   sound program shares), by name: lvalues through board() */

/* data in the program ROM symbols.txt labels */

/* numbers the code uses, by name (symbols.txt constant lines) */
#define TIME_DIGITS 0x3u
#define PLACE_NUMBER 0x4u
#define PLACE_COUNT 0x5u
#define REV_METER 0x6u
#define SHIFT_UP_HINT 0xEu
#define SPEED_UNIT_KMH 0x10u
#define SPEED_DIGITS 0x12u
#define CHOICE_FLAG 0x1Bu
#define LAP_TIMER 0x2Du
#define STAGE_INDICATOR 0x2Eu
#define CRASH_TEXT 0x2Fu
#define EXTEND_TIME 0x33u
#define BRANCH_ARROW_LEFT 0x34u
#define BRANCH_ARROW_RIGHT 0x35u
#define CHECKPOINT_BOARD_ROW 0x36u
#define WEST_EAST_PANEL 0x39u
#define SECONDS_PER_MINUTE 0x3Cu
#define ACCELERATION_SMOKE 0x44u
#define PALM_TREE 0x59u
#define SWORDFISH 0x165u
#define CYCLIST 0x185u
#define ELEPHANT 0x258u
#define TITLE_BOARD_PALMS 0x25Au
#define TITLE_SEAGULL 0x25Bu
#define TITLE_LOGO 0x25Du
#define TITLE_LOGO_COPY 0x25Eu
#define TITLE_LOGO_STRIPE 0x25Fu
#define ATTENDANT_WALKING 0x266u
#define AUTOMATIC_POSE 0x267u
#define MANUAL_POSE 0x268u
#define STANDING 0x269u
#define CAR_CAPTION_LETTERS 0x26Eu
#define ENTRY_COUNTDOWN_DIGITS 0x26Fu
#define WAITING_BANNER 0x28Bu
#define WAIT_A_MINUTE_BANNER 0x28Du
#define SELECT_CAR_HEADING 0x2B5u
#define AUTOMATIC_PANEL 0x2BDu
#define MANUAL_PANEL 0x2BEu
#define NOVICE_LABEL 0x2C1u
#define GEARS_LABEL 0x2C9u
#define CAR_GEARS_CAPTION 0x2D1u
#define RANKING_TITLE_LEFT 0x2D2u
#define RANKING_TITLE_RIGHT 0x2D3u
#define NAME_ENTRY_FONT 0x2DEu
#define GAME_OVER_BANNER 0x2F4u
#define CONGRATULATIONS 0x2F5u
#define WINNER 0x2F6u
#define LOSER 0x2F7u
#define RACE_PLACES 0x2F8u
#define ROUTE_MAP_LEG 0x306u
#define CAR_NAME_FONT 0x346u
#define SANTA_SLEIGH 0x3A0u
#define ORCA 0x3A2u
#define SECONDS_PER_HOUR 0xE10u
#define EEPROM_WRITE_LIMIT 0x2710u
#define SECONDS_PER_DAY 0x15180u
#define BOARD_OFF_LOOPS 0x16000u
#define LOW_ROM_TESTED_BYTES 0x3FFF8u
#define HIGH_ROM_TESTED_BYTES 0xFF000u

/* the game's structures in work RAM */
#pragma pack(push, 1)
/* a clip command of the sprite list as an object keeps it ready: sprites listed after it are drawn only inside its
   area; crest_clip_update fills one and draw_object_command copies it */
struct sprite_clip_command
{
	uint16_t command;    /* marks the list entry as a clip command; set by crest_clip_update */
	uint16_t bottom;     /* last screen line of the area; crest_clip_update puts it just above the crest */
	uint16_t left;       /* first screen column of the area; crest_clip_update sets 0 */
	uint16_t right;      /* last screen column of the area; crest_clip_update sets 319 */
	uint16_t rest[0x4];  /* the other four words of the list entry, copied with it by video_sprite_command;
	                        crest_clip_update leaves them alone */
};

/* a time held by an object as a line of text with its screen place, drawn with draw_text: lap timer, goal and name
   entry */
struct time_text
{
	uint16_t x;               /* screen x where the time's text starts */
	uint16_t y;               /* screen y of the time's text */
	uint16_t attribute;       /* attribute of the text's sprites, which picks its colour; the lap timer changes it
	                             while a split stays shown */
	uint8_t characters[0x8];  /* the time as time_to_text writes it: minutes, seconds and hundredths with their
	                             marks, closed by 0 */
};

/* the time of one player's row on the checkpoint board, as text */
struct row_time
{
	uint8_t characters[0x8];  /* the row's time or gap as minutes, seconds and hundredths with their marks, closed by
	                             0 */
};

/* the line of text of the name being entered, as draw_text takes it: where, in what attribute and which characters */
struct name_text
{
	uint16_t x;            /* screen x of the name's text, in pixels */
	uint16_t y;            /* screen y of the name's text, in pixels */
	uint16_t attribute;    /* attribute the sprites of the name's characters are drawn with */
	uint8_t letters[0x4];  /* the three characters of the name and the 0 that ends it */
};

/* one of the three digits of the time left, kept by time_digits_draw so that it can flip when it changes */
struct time_digit
{
	int8_t flip;         /* flip of the digit: 0 still, 1 squeezing shut, -1 opening again as the new digit */
	uint8_t digit;       /* the digit 0-9 being shown */
	uint16_t width;      /* width scale the digit is drawn with: 256 full size, down or up 64 a frame during a flip */
	uint32_t remaining;  /* value of the digits from this one upwards when it last changed; 0 marks a leading zero,
	                        left out (the units are always drawn) */
};

/* one of the two people seated in a race car, as race_car_draw draws it on the body. pad_: a byte of the record that
   nothing in the C reads or writes */
struct race_car_rider
{
	uint32_t seat_places;  /* table of this seat's places by the car's view, from race_car_rider_places; also read
	                          for the goal scene */
	uint16_t animation;    /* animation of this person for the first view of the car; the car's view is added to it */
	uint16_t palette;      /* sprite palette of this person */
	uint8_t gesture_mask;  /* all ones when this person is left out while the car's gesture_shown is set, so that the
	                          gesture takes its place; 0 always drawn */
	uint8_t pad_09[0x1];
	uint8_t frame;         /* frame of the person's animation: 1 up to frames while the car moves, 0 when it stands */
	uint8_t frames;        /* number of frames the person's animation cycles through */
	uint8_t pad_0C[0x4];
};

/* one of the two sprays at a race car's wheels (dust, smoke, water...), drawn by race_car_draw_spray. pad_: a byte
   of the record that nothing in the C reads or writes */
struct race_car_spray
{
	uint32_t kind_animations;  /* table of the spray's animation for each kind */
	uint32_t wheel_places;     /* table of the spray's places by the car's view */
	uint32_t effect;           /* the wheel effect in the car's race record this spray shows; a non zero value sets
	                              the kind */
	uint8_t frame;             /* next frame of the spray's cycle; 0 and its side not spraying, nothing is drawn */
	uint8_t side;              /* bit of the race record's wheel_effect_sides that starts this spray: 2 or 1 */
	uint8_t kind;              /* kind of spray shown, the last non zero wheel effect of the record */
	uint8_t pad_0F[0x1];
};

/* one object of a screen's object loop: run_objects calls its handler each frame and draw_object draws it; these
   members are common to all, and each family has its own view of the bytes. pad_: bytes the common view does not
   name, many of them members of the families' views; start_object clears them with the object */
struct object
{
	uint8_t flags;       /* bit 0 live, 1 not drawn, 5 drawn the frame before, 6-7 mirrored; on the screen car's
	                        object bit 2 a hit, bit 3 immune */
	uint8_t flags_high;  /* bits 8-15 of the flags word: none is tested; cleared with flags to end an object,
	                        published with them in car_flags */
	union
	{
		struct
		{
			uint16_t flags_upper;        /* bits 16-31 of the flags word: the draw routines write them back with the
			                                rest, none is tested */
			uint32_t handler;            /* number of the function run_objects calls for it each frame */
			uint8_t slot;                /* its slot in the screen's object area, set by start_object; run_objects
			                                frees it when the object dies */
			uint8_t number;              /* what its starter numbers it by: its place in a start list
			                                (start_object_list) or a choice flag's player */
			uint8_t car;                 /* car of a choice flag or of the coin prompt's little car, 0-7; set by the
			                                object that starts it */
			uint8_t car_colour;          /* car whose colours the coin prompt's little car and message take, 0-7; set
			                                by coin_prompt_update */
			uint8_t state;               /* step its handler is at, from 0: most handlers switch on it and count it
			                                up */
			uint8_t pad_0D[0x7];
			uint32_t parent;             /* object that started it; families read it under their own names
			                                (car_select, leader and others) */
			uint32_t parameter;          /* what the road's stream or the traffic list gives a new object, mostly its
			                                record; families read it under their own names */
			int16_t position;            /* segment of the road it stands at, counted as window_segment is */
			uint8_t pad_1E[0x2];
			int16_t x_offset;            /* on the road, its place across from the centre, or from the edge side
			                                picks, scaled by distance */
			uint8_t pad_22[0x2];
			int16_t y_offset;            /* on the road, its height against the surface, negative up, scaled by
			                                distance */
			uint8_t pad_26[0x2];
			uint16_t position_fraction;  /* how far past its segment it is toward the next, 0-127 */
			uint8_t pad_2A[0x6];
			uint16_t x;                  /* screen x: set by the object for screen draw modes (before the scroll is
			                                taken off), or where a road draw mode lands it */
			uint16_t y;                  /* screen y: set by the object for screen draw modes (before the scroll is
			                                taken off), or where a road draw mode lands it */
			uint16_t width_scale;        /* width zoom when drawn at x, y (draw modes 0 and 10): 256 is the sprite's
			                                own width */
			uint16_t height_scale;       /* height zoom when drawn at x, y (draw modes 0 and 10): 256 is the sprite's
			                                own height */
			uint16_t animation;          /* animation it shows, a number in sprite_animations */
			uint16_t palette;            /* its colours, a number in sprite_palettes */
			uint16_t depth_layer;        /* layer of the sprite list it is drawn in, later layers over earlier; road
			                                draw modes take it from the road's segment */
			uint8_t draw_mode;           /* how draw_object places it: 0 at x, y on the screen, 6 a list command, 8
			                                one unzoomed piece, 10 smoothed; 2-5, 7, 9, 11 on the road */
			int8_t side;                 /* road edge x_offset is counted from: -1 or 1 times the segment's half
			                                width, 0 the centre */
			uint8_t frame;               /* picture of the animation it shows, from 0 */
			uint8_t frame_time;          /* frames each picture of the animation lasts; 0 holds the picture */
			int8_t frame_countdown;      /* frames left of the picture shown, counted down by animation_advance */
			uint8_t size_step;           /* which size step of each piece is drawn: 0 from animation_start, picked by
			                                distance for road rows */
			uint8_t scale_shift;         /* times the road's scale is doubled for its size, negative halves it */
			uint8_t pad_45[0xB];
			uint32_t previous_place;     /* where the values it was last drawn with are kept (sprite_places), for the
			                                halfway copy of its sprites */
			uint8_t pad_54[0x2C];
			uint32_t list_data;          /* data the object list that starts it gives it; families read it under
			                                their own names */
			uint8_t pad_84[0x7C];
		};
		/* a sound repeated at random along a stretch of road, started by the stage's object stream and run by
		   ambient_sound_update */
		struct
		{
			uint8_t pad_02[0xE];
			int16_t end_position;  /* car segment at which the sounds stop: the car's segment at the start plus
			                          length */
			uint8_t countdown;     /* frames until the sound plays again, picked at random from 15 to 78 */
			uint8_t pad_13[0x5];
			uint32_t length;       /* segments of road the sound lasts, given by the stream record's parameter */
		} ambient_sound;
		/* the common animation timing bytes as a view of their own; no use by this name */
		struct
		{
			uint8_t pad_02[0x3F];
			uint8_t frame_time;      /* unused by this name: the same byte as object.frame_time */
			int8_t frame_countdown;  /* unused by this name: the same byte as object.frame_countdown */
		} animation_view;
		/* the northern lights in the sky: aurora_update slides them in, shows their animations in turn and draws
		   them every other frame */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t animation_frames;  /* frames each animation of the list is shown, from the record */
			uint8_t pad_0A[0x6];
			uint8_t countdown;         /* frames left of the animation shown; the lights are drawn only when it is
			                              odd */
			uint8_t pad_11[0x7];
			uint32_t animation_list;   /* next entry of the record's list of animations; a negative entry goes back
			                              in the list */
		} aurora;
		/* the AUTOMATIC TRANSMISSION panel of the transmission choice (automatic_panel_show), started by
		   transmission_choice_run */
		struct
		{
			uint8_t pad_02[0x12];
			uint32_t choice;        /* the transmission_choice object that started it; its x and y slide the panel */
			uint32_t palette_list;  /* next palette in transmission_panel_palette_steps, moved on by step_palette
			                           while automatic is picked */
			uint8_t pad_1C[0x4];
			int16_t x_offset;       /* no use by this name: the C uses the object's x_offset; the panel is drawn at
			                           this x less the choice's x */
			uint8_t pad_22[0x2];
			int16_t y_offset;       /* no use by this name: the C uses the object's y_offset; the panel is drawn at
			                           this y less the choice's y */
		} automatic_panel;
		/* a sprite on the background's panorama: backdrop_near_update keeps the near ones, the unused
		   backdrop_far_update the far ones; started with the stage's scenery */
		struct
		{
			uint8_t pad_02[0xB];
			uint8_t leaving;      /* set once screen backdrops_leaving is: the sprite ends as soon as it is off the
			                         screen */
			uint8_t pad_0E[0x12];
			uint16_t panorama_x;  /* the sprite's place along the panorama: taken from the background's scroll,
			                         modulo 1024, to give its x */
			uint8_t pad_22[0x2];
			uint16_t height;      /* how high up the background it stands: its y is this plus 255 less screen
			                         background_scroll_y */
			uint8_t pad_26[0x2];
			uint16_t half_width;  /* half the sprite's width in screen dots; backdrop_off_screen reads it for every
			                         kind of backdrop sprite */
			uint8_t pad_2A[0x56];
			uint32_t data;        /* its backdrop_record in the program's data, read by backdrop_near_start and
			                         backdrop_far_start */
		} backdrop;
		/* a background sprite that changes between two palettes each frame: unused backdrop_flashing_start sets it
		   up, backdrop_flashing_update runs it */
		struct
		{
			uint8_t pad_02[0xB];
			uint8_t leaving;         /* set once screen backdrops_leaving is: the sprite ends as soon as it is off
			                            the screen */
			uint8_t pad_0E[0x2];
			uint16_t other_palette;  /* the palette not in use this frame, swapped with the sprite's palette each
			                            frame */
			uint8_t pad_12[0xE];
			uint16_t panorama_x;     /* the sprite's place along the panorama: taken from the background's scroll,
			                            modulo 1024, to give its x */
			uint8_t pad_22[0x2];
			uint16_t height;         /* how high up the background it stands: its y is this plus 255 less screen
			                            background_scroll_y */
			uint8_t pad_26[0x2];
			uint16_t half_width;     /* half the sprite's width in screen dots; backdrop_off_screen reads it as
			                            backdrop.half_width */
			uint8_t pad_2A[0x56];
			uint32_t data;           /* its backdrop_record in the program's data, read by backdrop_flashing_start */
		} backdrop_flashing;
		/* a landmark on the horizon that grows as the car approaches: backdrop_landmark_start sets it up,
		   backdrop_landmark_update runs it */
		struct
		{
			uint8_t pad_02[0xB];
			uint8_t leaving;          /* set once screen backdrops_leaving is: the landmark ends as soon as it is off
			                             the screen */
			uint8_t pad_0E[0x2];
			uint16_t approach_start;  /* road segment its growth is measured from: the car's window_segment at the
			                             start less the record's approach_distance */
			uint8_t pad_12[0xE];
			uint16_t panorama_x;      /* the landmark's place along the panorama: taken from the background's scroll,
			                             modulo 1024, to give its x */
			uint8_t pad_22[0x2];
			uint16_t height;          /* how high up the background it stands: its y is this plus 255 less screen
			                             background_scroll_y, limited by road_top_line */
			uint8_t pad_26[0x2];
			uint16_t half_width;      /* half the sprite's width in screen dots; backdrop_off_screen reads it as
			                             backdrop.half_width */
			uint8_t pad_2A[0x56];
			uint32_t data;            /* its backdrop_record in the program's data, read by backdrop_landmark_start */
		} backdrop_landmark;
		/* a background sprite drawn every other frame so that it looks faint: backdrop_translucent_start sets it up,
		   backdrop_translucent_update runs it */
		struct
		{
			uint8_t pad_02[0xB];
			uint8_t leaving;      /* set once screen backdrops_leaving is: the sprite ends as soon as it is off the
			                         screen */
			uint8_t pad_0E[0x2];
			uint8_t frame_count;  /* frames counted by backdrop_translucent_update; the sprite is drawn only when it
			                         is even */
			uint8_t pad_11[0xF];
			uint16_t panorama_x;  /* the sprite's place along the panorama: taken from the background's scroll,
			                         modulo 1024, to give its x */
			uint8_t pad_22[0x2];
			uint16_t height;      /* how high up the background it stands: its y is this plus 255 less screen
			                         background_scroll_y */
			uint8_t pad_26[0x2];
			uint16_t half_width;  /* half the sprite's width in screen dots; backdrop_off_screen reads it as
			                         backdrop.half_width */
			uint8_t pad_2A[0x56];
			uint32_t data;        /* its backdrop_record in the program's data, read by backdrop_translucent_start */
		} backdrop_translucent;
		/* a bar of the bar picture no code starts: placed by bar_picture_start, flies to its place
		   (bar_picture_bar_fly) and stays there (bar_picture_bar_draw) */
		struct
		{
			uint8_t pad_02[0xE];
			int16_t speed_x;   /* pixels a frame across: random -8 to 7 at the start, then 1 more or less each frame
			                      toward target_x */
			int16_t speed_y;   /* pixels a frame down: random -8 to 7 at the start, then 1 more or less each frame
			                      toward target_y */
			uint8_t pad_14[0x6C];
			int16_t target_x;  /* x of the bar's place on the screen, set by bar_picture_start */
			int16_t target_y;  /* y of the bar's place on the screen, set by bar_picture_start */
			uint32_t scales;   /* the bar's width scale in the low half and height scale in the high half, set by
			                      bar_picture_start */
		} bar_picture;
		/* the arrow of the way taken at a fork, at the bottom of the screen: branch_arrow_update cycles its colours,
		   then grows it and drops it off the screen */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t leave_segment;  /* race segment at which the arrow stops cycling and starts to drop out */
			uint8_t pad_12[0x6];
			uint32_t palette_list;   /* next entry of branch_arrow_palette_steps, the arrow's colour cycle */
		} branch_arrow;
		/* the man by the car in front on the car select's turntable (car_attendant_run), started by car_select_run */
		struct
		{
			uint8_t pad_02[0x12];
			uint32_t car_select;  /* the car select object, read for the turntable's angle and what has been chosen */
			uint8_t pad_18[0x4];
			uint16_t size;        /* his sprite size on the turntable, which turntable_draw multiplies by the
			                         perspective scale */
			uint8_t pad_1E[0x2];
			int16_t side_offset;  /* angle he has stepped to one side of the chosen car: 0 to 128, by 32 a frame, 128
			                         being the manual side */
			uint8_t pad_22[0xA];
			uint16_t angle;       /* his place round the turntable, 4096 a turn like the cars' (car model times 512);
			                         he walks 32 a frame to the front */
			uint16_t radius;      /* his distance from the turntable's centre */
		} car_attendant;
		/* the caption of the car in front on the car select (car_caption_show), started by car_select_run; it blinks */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t shown_car;    /* car model the caption was last shown for: a change shows it again at once */
			uint8_t pad_0A[0x6];
			uint16_t timer;       /* frames left of the caption shown, or hidden */
			uint8_t pad_12[0x2];
			uint32_t car_select;  /* the car select object, read for car_chosen; handed on to car_gears_caption */
		} car_caption;
		/* the gearboxes under the car's caption (car_gears_caption_show), started by car_caption_show; it blinks */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t shown_car;    /* car model the gearbox caption was last shown for, 255 at first: a change shows
			                         it at once */
			uint8_t pad_0A[0x6];
			uint16_t timer;       /* frames left of the gearbox caption shown, or hidden */
			uint8_t pad_12[0x2];
			uint32_t car_select;  /* the car select object, set by car_caption_show and read for car_chosen */
		} car_gears_caption;
		/* one letter of the presented car's name, started by car_name_start: waits, slides in from the right, stays
		   and slides out (car_name_letter_update) */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t character;      /* the letter it shows, used as the frame of the font; set by car_name_start */
			uint8_t pad_0A[0x6];
			uint8_t delay;          /* frames the letter stays hidden before sliding in, 2 more for each letter; set
			                           by car_name_start */
			uint8_t slide_frames;   /* frames of the slide in from the right still to go, from 14 */
			uint16_t frames_left;   /* frames until the letter slides out to the left, from 120 */
			uint8_t pad_14[0x4];
			uint32_t palette_list;  /* next entry of the colour cycle the letter runs, read by step_palette */
		} car_name_letter;
		/* the picture of the car presented in the attract mode: car_presentation_update draws it, cycles its colours
		   and starts the car's name */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t timer;               /* grows by 1200 when the staff credits code is entered
			                                 (staff_credits_code_watch); nothing in the C reads it */
			uint8_t palette_step;         /* which list of car_presentation_palette_cycle is queued next */
			uint8_t pad_13[0x1];
			uint32_t staff_credits_code;  /* the object watching the controls for the staff credits code; nothing in
			                                 the C reads it */
		} car_presentation;
		/* the car radio of a screen in a race: car_radio_start sets it up, car_radio_update plays songs and the
		   station, car_radio_talk is its DJ */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t car_number;         /* this screen's car number, for the DJ remark about the own car */
			uint8_t stage;              /* last route_stage seen; when it changes, car_radio_update clears screen
			                               nearing_fork */
			uint8_t queued_message;     /* DJ message to say next, 0 none; dropped while another message plays */
			uint8_t pad_0C[0x1];
			uint8_t talk_step;          /* what the DJ says: 0 the opening, 1 a car number, 2 its car model, 3 the
			                               end of the introductions, 4 messages and remarks, 5 nothing */
			uint8_t pad_0E[0x2];
			uint8_t timer;              /* frames left of the current wait of the radio around a fork
			                               (car_radio_update) */
			uint8_t pad_11[0x7];
			uint32_t title;             /* the song title object on the screen, NULL once it is gone */
			uint8_t pad_1C[0x10];
			uint16_t buttons;           /* buttons newly pressed this frame, 0 once the race is over; set by
			                               car_radio_read_buttons */
			uint8_t pad_2E[0xA];
			uint32_t remark_list;       /* routines left of the DJ remark list being said, NULL none */
			uint8_t pad_3C[0x44];
			uint8_t car_models[0x8];    /* car model of each car number 0-7 in the race, 255 where there is none; the
			                               DJ introduces them */
			uint8_t cars_to_introduce;  /* cars the DJ has still to introduce, from the race's number of racers */
			uint8_t next_car_number;    /* car number the DJ introduces next; numbers with no car are skipped */
		} car_radio;
		/* the car select (car_select_run, started by car_select_start): turntable, choice of car and transmission;
		   the screen's other objects point to it */
		struct
		{
			uint8_t pad_02[0x7];
			int8_t turn;                       /* frames left of the turn to the next car, 16 a car: positive adds to
			                                      angle, negative takes from it, 0 still */
			int8_t turn_delay;                 /* counted down by the wheel (car_select_turn_delays) while still;
			                                      when it runs out the turntable turns, and it starts again at 15 */
			uint8_t confirm_delay;             /* frames left before the gas or START can confirm (30), counted down
			                                      by car_select_wait_confirm */
			uint8_t pad_0C[0x1];
			uint8_t gas_down;                  /* the gas pedal for confirming: 0 waiting to be pressed, 1 pressed
			                                      and waiting to be let up */
			uint8_t rowscroll_copies;          /* set to 3 by car_select_skew_floor; car_select_update_rowscroll
			                                      counts it down and copies the floor's line scroll while 2 or 1 */
			uint8_t choice_turn;               /* car_select_turn_to_choice's step: 0 waiting for the choice, 1
			                                      turning to the chosen car, 2 done */
			uint16_t timer;                    /* frames left of a wait: 30 before the turntable comes in, 60 before
			                                      the music fades */
			uint8_t pad_12[0xA];
			uint16_t time_left;                /* frames left to choose, 630 at the start, shown in seconds; at least
			                                      180 once the car is chosen */
			uint8_t pad_1E[0x6];
			uint16_t angle;                    /* the turntable's angle, 4096 a turn and 512 a car; read by
			                                      everything that stands on it */
			uint8_t pad_26[0x2];
			uint16_t top_scroll;               /* line scroll of the top 104 lines, one more each frame
			                                      (car_select_update_rowscroll) */
			uint8_t pad_2A[0x2];
			uint8_t car_chosen;                /* 255 once the car is confirmed or time runs out; read by the
			                                      turntable, the attendant and the captions */
			uint8_t transmission_chosen;       /* 255 once the transmission is confirmed or time runs out */
			uint8_t pad_2E[0x6A];
			uint32_t scroll_x_address;         /* where the first tile layer's horizontal scroll is set: it follows
			                                      the turntable's angle */
			uint32_t scroll_y_address;         /* where the first tile layer's vertical scroll is set, 0 here */
			uint32_t rowscroll_address;        /* the line scroll table of the turntable's floor, pages of 1024 lines */
			uint32_t rowselect_address;        /* the line select table, filled once by car_select_run */
			uint32_t second_scroll_x_address;  /* where the second tile layer's horizontal scroll is set, slid by
			                                      transmission_choice_run with the panels */
			uint32_t second_scroll_y_address;  /* where the second tile layer's vertical scroll is set: from 224 down
			                                      to 0 as the panels come in */
			uint8_t entry_over;                /* 255 once the game's entry time is over: the car select then marks
			                                      the player ready and waits for the others */
		} car_select;
		/* the other players on the car select (car_select_entries_run): their car numbers on the LCD and flags over
		   their cars */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t own_number;       /* this screen's car number, whose LCD digit blinks */
			uint8_t digit_toggle;     /* XORed into the LCD to swap this screen's digit and the underscore */
			uint8_t blink_timer;      /* frames left until the own digit swaps again, 8 */
			uint8_t pad_0C[0x4];
			uint8_t frames;           /* frames counted; half of it, modulo 16, indexes car_select_entries_flag_blink */
			uint8_t pad_11[0x1];
			uint8_t flags_visible;    /* 1 while the blink pattern shows the flags, 0 while it hides them; read by
			                             choice_flag_follow */
			uint8_t pad_13[0x1];
			uint32_t car_select;      /* the car select object, read by choice_flag_follow for the turntable's angle */
			uint32_t race_order;      /* where the host record's racer_count is, with the race's players after it */
			uint8_t pad_1C[0x24];
			uint32_t shown_players;   /* one bit a player: its choice already has a flag */
			uint8_t pad_44[0x3C];
			uint32_t car_flags[0x8];  /* by car model, the first flag put over that car, NULL none: further players'
			                             flags stack on it */
		} car_select_entries;
		/* the times at a checkpoint in rows, one per car that has passed it, in passing order:
		   checkpoint_board_update; part of the race's objects */
		struct
		{
			uint8_t pad_02[0x8];
			uint8_t checkpoints_seen;        /* checkpoints the screen's car had passed when last looked; a change
			                                    brings the board up */
			uint8_t checkpoint;              /* checkpoint whose times are on the board, 0-5 */
			uint8_t pad_0C[0x1];
			uint8_t blink_timer;             /* frames left until the screen's own row changes between shown and
			                                    hidden */
			uint8_t blink_on;                /* whether the screen's own row is drawn while it blinks: 4 shown, 0
			                                    hidden */
			uint8_t rows_shown;              /* rows that have appeared and not yet slid out; at 0 the rows are reset
			                                    for the next checkpoint */
			uint16_t leave_segment;          /* segment of the screen's car at which the rows slide out; 0 once
			                                    reached */
			uint8_t row;                     /* row being worked on in this frame's pass over the rows, 0 the first
			                                    car's */
			uint8_t rows_left;               /* rows still to go through in this frame's pass, from the cars that
			                                    have passed the checkpoint */
			uint32_t passing_order;          /* entry of the screen's checkpoint_order holding the player of the
			                                    current row */
			uint32_t checkpoint_count;       /* points at the screen's count of checkpoints passed by its own player */
			uint16_t leader_time;            /* first car's time at the checkpoint in hundredths of a second; the
			                                    other rows show their gap to it */
			uint8_t pad_1E[0x62];
			uint32_t car_sprites[0x8];       /* small car image of each player, by the player's car model: animation
			                                    in the low half, palette in the high one */
			uint16_t row_offsets[0x8];       /* x offset of each player's row in pixels: slides in from 256 to 0 and
			                                    out to -256, 16 a frame */
			struct row_time row_times[0x8];  /* time or gap text of each player's row */
			uint8_t row_steps[0x8];          /* step of each player's row: 0 not yet shown, 1 sliding in, 2 staying,
			                                    3 sliding out, 4 gone */
		} checkpoint_board;
		/* the flag over a car another player has chosen (choice_flag_start, then choice_flag_follow), started by
		   car_select_entries_run */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t player;     /* the player whose choice it marks, read by choice_flag_number_start */
			uint8_t car;        /* no use by this name: the C uses the object's car, the chosen car model, for the
			                       flag's palette and place */
			uint8_t pad_0B[0x7];
			uint8_t visible;    /* 1 while the blink shows the flag; read by the flag stacked on it and by its number */
			uint8_t pad_13[0x1];
			uint32_t entries;   /* the car_select_entries object, read by choice_flag_follow for the blink and the
			                       turntable */
			uint32_t top_flag;  /* on the first flag of a car, the last flag stacked there, which the next one goes
			                       on */
			uint8_t pad_1C[0x8];
			uint16_t angle;     /* place of the flag's car round the turntable, 4096 a turn: car model times 512 */
		} choice_flag;
		/* the car number on a choice flag (choice_flag_number_start, then choice_flag_number_follow), started with
		   the flag */
		struct
		{
			uint8_t pad_02[0x10];
			uint8_t visible;  /* the visible of its flag, copied while the flag is drawn: 1 draws the number */
			uint8_t pad_13[0x1];
			uint32_t flag;    /* the flag it is drawn on */
		} choice_flag_number;
		/* the prompt for coins or the ignition key: coin_prompt_update starts a round every 30 frames and sets the
		   LCD's text to scroll */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t message;       /* prompt of the round: 0 insert coins, 1 insert more coins, 2 turn the ignition
			                          key; read also by the message object */
			uint8_t next_car;      /* car 0-7 that crosses in the next round, from the screen's car_number */
			uint8_t car;           /* car 0-7 of the current round, whose colour the message takes */
			uint8_t pad_0C[0x4];
			uint8_t round_frames;  /* frames until the next round starts, from 30 */
		} coin_prompt;
		/* the little car that crosses the coin prompt (coin_prompt_car_drive); no use by this name, it is read
		   through the common view */
		struct
		{
			uint8_t pad_02[0x8];
			uint8_t car;         /* unused by this name: the same byte as object.car */
			uint8_t car_colour;  /* unused by this name: the same byte as object.car_colour */
		} coin_prompt_car;
		/* the INSERT COIN(S) message of one round of the coin prompt: appears, animates in and stays
		   (coin_prompt_message_update) */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t message;     /* which message it shows (0 or 1), set by coin_prompt_update; it ends when the
			                        prompt's message differs */
			uint8_t pad_0A[0x1];
			uint8_t car_colour;  /* car colour of the round, set by coin_prompt_update; picks the message's palette */
			uint8_t pad_0C[0x4];
			uint8_t frames;      /* frames left of the current phase: 6 waiting, then 22 animating in, then 30 one
			                        layer back */
			uint8_t pad_11[0x3];
			uint32_t prompt;     /* the coin_prompt object that started the message */
		} coin_prompt_message;
		/* the credits line: credit_display_update writes it and draws its digits with credit_display_digit, using
		   this one object */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t digit_kind;  /* digit to draw next: 0 of the credits, 1 the coins in, 2 the coins a credit costs */
			uint8_t digit;       /* frame to draw: a font character for the credits, the number itself for the coins */
		} credit_display;
		/* cuts the sprites beyond the road's crests: each frame crest_clip_update puts its clip command in the depth
		   layer of each crest that needs one */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t crest;                    /* index of the crest being looked at, from 0 up to the screen's
			                                     crest_count */
			uint8_t pad_11[0x27];
			uint32_t clip_entry;              /* the entry draw_object_command copies into the sprite list: points at
			                                     clip */
			uint8_t pad_3C[0x44];
			struct sprite_clip_command clip;  /* its clip command: from the top of the screen down to the crest,
			                                     across the whole width */
		} crest_clip;
		/* one picture of the captions over the demo race, started by demo_captions_start and shown by
		   demo_caption_update */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t record;        /* which entry of demo_caption_pictures it shows, set by whoever starts it */
			uint8_t pad_0A[0x6];
			uint16_t frames_left;  /* frames left on the screen */
		} demo_caption;
		/* the clock of the demo race's captions: demo_captions_run starts each group of captions at its frame */
		struct
		{
			uint8_t pad_02[0xE];
			uint32_t frames;    /* frames since it started, counted in the low half; compared with the frame of the
			                       next cue */
			uint8_t pad_14[0x6C];
			uint32_t timeline;  /* next cue of timeline_1AFC0 to run */
		} demo_captions;
		/* an object of draw mode 6, such as crest_clip_update's clip: draw_object_command copies its ready command
		   into the sprite list */
		struct
		{
			uint8_t pad_02[0x36];
			uint32_t entry;  /* the command copied into the sprite list, which crest_clip_update sets as clip_entry */
		} draw_object_command;
		/* an object of draw mode 1: draw_object_entry copies its ready sprite into the sprite list; nothing sets
		   that draw mode */
		struct
		{
			uint8_t pad_02[0x36];
			uint32_t entry;  /* the ready sprite entry copied into the sprite list */
		} draw_object_entry;
		/* the couple who drive the chosen car (driver_couple_start), started by transmission_choice_run */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t left_side;  /* 1 draws the couple on the left (automatic chosen), 0 on the right (manual) */
		} driver_couple;
		/* the WAITING YOUR ENTRY banner of the entry countdown (entry_banner_blink) */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t blink;  /* frames counted: the banner is drawn 16 of every 32 */
		} entry_banner;
		/* the ring of copies of a car round the entry countdown (entry_car_ring_draw), started by
		   entry_countdown_start */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t copies;  /* frames left in the countdown's second, set by entry_countdown_count: cars in the
			                    ring, 16 at most; at 0 the car changes */
			uint8_t pad_11[0x1];
			uint8_t car;     /* car model of the ring, 0-7, the next one each time copies is 0 */
		} entry_car_ring;
		/* the countdown of the entry time on a seat with no player (entry_countdown_start, then
		   entry_countdown_count) */
		struct
		{
			uint8_t pad_02[0x12];
			uint32_t car_ring;  /* the ring of cars, given the frames left in each second */
		} entry_countdown;
		/* starts the cars that come up the road behind the entry countdown (entry_traffic_run) */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t delay;  /* frames left after starting a car before another may start, 10 */
		} entry_traffic;
		/* a car coming up the road behind the entry countdown (entry_traffic_car_drive), started by
		   entry_traffic_run */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t car;          /* car model, 0-7, at random: its sprites and the sound it makes going by */
			uint8_t pad_0A[0x6];
			uint16_t path_step;   /* next step of traffic_path; a step of size 0 ends the car */
			uint16_t spin_delay;  /* frames left before the rare spinning car starts to spin, 45 */
		} entry_traffic_car;
		/* the EXTEND TIME message under the time left, blinking for 90 frames: started by
		   time_left_display_check_extension */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t frames;  /* frames left of the message */
			uint8_t pad_11[0x1];
			uint8_t blink;   /* frame count of the blink: the message is hidden 4 frames of every 8 */
		} extend_time_message;
		/* the man waving a chequered flag at each fork and at the goal, run by flagman_update */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t draw_distance;      /* the screen's draw distance in segments when he was set up; nothing reads
			                                it */
			uint8_t pad_12[0x6];
			uint32_t record;             /* its record in the program's data, a struct flagman_record */
			int16_t position;            /* segment of the course he stands at */
			uint8_t pad_1E[0x2];
			int16_t x_offset;            /* place across the road from its centre, scaled with distance */
			uint8_t pad_22[0x2];
			int16_t y_offset;            /* height from the road, negative up, scaled with distance */
			uint8_t pad_26[0x19];
			int8_t side;                 /* side of the road from the record; the way he is drawn does not read it */
			uint8_t pad_40[0x16];
			int16_t appear_position;     /* segment the view must pass before he is drawn: position less the draw
			                                distance */
			int16_t trigger_position;    /* segment 30 before his position; nothing reads it */
			uint8_t pad_5A[0x26];
			uint16_t in_view_animation;  /* animation started when he comes into view, the flag waving; from the
			                                record */
		} flagman;
		/* a row of scenery whose palette changes every frame, for flashing lights; set up and run by
		   flashing_scenery_update */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t spacing;        /* segments from one item of the row to the next */
			uint16_t count;          /* number of items in the row */
			uint8_t pad_14[0x4];
			uint32_t palette_cycle;  /* next palette in the record's list, one taken each frame; a negative entry
			                            goes back in the list */
			int16_t position;        /* segment of the course the row starts at */
			uint8_t pad_1E[0x2];
			int16_t x_offset;        /* place across the road, added to side times the road's half width */
			uint8_t pad_22[0x2];
			int16_t y_offset;        /* height from the road, negative up, scaled with distance */
			uint8_t pad_26[0x19];
			int8_t side;             /* multiple of the road's half width added to x_offset: which side of the road
			                            the row stands on */
			uint8_t pad_40[0x5];
			uint8_t size_table;      /* which of the size lists road_row_draw picks the sprite sizes from */
			uint8_t pad_46[0x10];
			int16_t first_position;  /* segment of the first item; road_row_draw moves it up past the items left
			                            behind */
			int16_t end_position;    /* segment just past the last item; the object ends once the view reaches it */
			uint8_t pad_5A[0x6];
			uint32_t hit_box;        /* box of each item in the record, a struct item_hit_box, for the crash check */
		} flashing_scenery;
		/* the branch of a fork the car did not take, drawn by fork_branch_draw as a strip of road sprites curving
		   away */
		struct
		{
			uint8_t pad_02[0x1A];
			int16_t position;        /* segment of the course the strip starts at */
			uint8_t pad_1E[0x38];
			int16_t start_position;  /* segment the curve away from the road is measured from: the object's position */
			int16_t end_position;    /* segment 40 past the start; the object ends once the view reaches it */
			uint8_t pad_5A[0x26];
			int32_t direction;       /* -1 or 1, the sign of the curve added to the road's screen x: which way the
			                            branch curves away */
		} fork_branch;
		/* raises and tilts the view before a fork so that it is seen from above, then lowers it: fork_camera_update */
		struct
		{
			uint8_t pad_02[0x1A];
			int16_t position;         /* race segment at which the view starts to rise */
			uint8_t pad_1E[0x62];
			uint16_t lift_step;       /* amount the view's pitch lift goes up or down each frame */
			uint16_t tilt_step;       /* amount the view's shift lift changes each frame, opposite to the pitch lift */
			uint16_t lift_height;     /* pitch lift at which the view stops rising, set by the car model */
			uint16_t lower_position;  /* race segment at which the view starts to come down again, 224 past position */
		} fork_camera;
		/* GAME OVER at the centre of the screen: game_over_banner_show grows it from tiny and keeps it up; started
		   when a one-player race ends short of the goal */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t timer;  /* frames left of the banner's growth, from 15 */
		} game_over_banner;
		/* the gear at the bottom right: gear_indicator_update draws it and takes the shift buttons */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t redline_frames;  /* frames in a row with the revs at the limit below top gear and the car
			                             moving; 150 bring the shift up hint */
			uint8_t pad_12[0x6E];
			uint8_t hint_started;     /* not 0 while a shift_up_hint has been started, so that only one is; cleared
			                             by the hint as it ends */
		} gear_indicator;
		/* the goal line and the finish display (Congratulations, total time, song title): goal_update */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t timer;         /* frames left of the current step of the finish display */
			uint8_t pad_12[0xA];
			int16_t position;       /* race segment of the goal line */
			uint8_t pad_1E[0x62];
			struct time_text text;  /* the screen car's total time, drawn under TOTAL TIME */
		} goal;
		/* an actor of the ending scene (car, driver, passenger and others) played from a script by goal_actor_run;
		   started by race_car_start_ending */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t counter;        /* frames counted of the script's wait, or passes counted of its repeat */
			uint8_t pad_12[0x2];
			uint32_t scene;          /* the screen car's object that started the ending: the actors take its layer,
			                            place and scale from it and set its state to 2 to end the scene */
			uint8_t pad_18[0x29];
			uint8_t frame_time;      /* task frames each frame of the actor's animation lasts, set with a new
			                            animation; 0 once the animation is over */
			int8_t frame_countdown;  /* task frames left of the animation frame shown, set from frame_time with a new
			                            animation */
			uint8_t pad_43[0x3D];
			uint32_t script;         /* next word of the actor's script to play */
			uint32_t step;           /* place in the script where the last step began; a repeat goes back to it */
		} goal_actor;
		/* the animals and dancers that go back and forth before a goal's crowd, run by the goal_parade updates */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t draw_distance;    /* the screen's draw distance in segments when it was set up; nothing reads it */
			uint8_t pad_12[0x6];
			uint32_t record;           /* its record in the program's data, a struct goal_parade_record */
			int16_t position;          /* segment of the course it moves at */
			uint8_t pad_1E[0x2];
			int16_t x_offset;          /* place across the road; x_speed is added on the way out and taken off on the
			                              way back */
			uint8_t pad_22[0x2];
			int16_t y_offset;          /* height from the road, negative up; set for the orca */
			uint8_t pad_26[0xA];
			int16_t screen_x;          /* screen x from the middle where it was last drawn; it turns round when this
			                              passes a turning point */
			uint8_t pad_32[0xD];
			int8_t side;               /* multiple of the road's half width added to x_offset when the draw mode
			                              measures from the road's edge */
			uint8_t pad_40[0x16];
			int16_t appear_position;   /* segment the view must pass before it is drawn: position less the draw
			                              distance */
			int16_t trigger_position;  /* segment 100 before its position; nothing reads it */
			uint8_t pad_5A[0x26];
			int16_t x_speed;           /* movement across the road each frame, from the record */
		} goal_parade;
		/* one piece of the turn the ignition key prompt, started in rounds when a game can start
		   (ignition_key_prompt_update) */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t piece;         /* which entry of ignition_key_prompt_pieces it shows: 0 the words, 1 the key with
			                          its arrow */
			uint8_t pad_0A[0x6];
			uint16_t frames_left;  /* frames left on the screen */
		} ignition_key_prompt;
		/* the texts of the ISDN connection screen: isdn_status_update */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t blink_counter;  /* frames counted while connecting; its bit of value 8 picks which of the two
			                           texts is printed */
		} isdn_status;
		/* a kangaroo that hops across the road ahead of the car, run by kangaroo_update */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t draw_distance;      /* segments ahead of the car it may get; once it moves on further than that
			                                it ends */
			uint8_t pad_12[0x6];
			uint32_t record;             /* its record in the program's data, a struct road_crosser_record */
			int16_t position;            /* segment of the course it is at; goes up as position_fraction fills */
			uint8_t pad_1E[0x2];
			int16_t x_offset;            /* place across the road; x_speed is added each frame while it hops */
			uint8_t pad_22[0x6];
			uint16_t position_fraction;  /* 128ths of a segment past position; gains a share of the car's speed each
			                                frame, so it moves faster when the car does */
			uint8_t pad_2A[0x6];
			int16_t screen_x;            /* screen x from the middle where it was last drawn; it ends once this
			                                leaves the screen */
			uint8_t pad_32[0xD];
			int8_t side;                 /* multiple of the road's half width added to x_offset when the draw mode
			                                measures from the road's edge */
			uint8_t pad_40[0x16];
			int16_t appear_position;     /* segment the view must pass before it is drawn: position less the draw
			                                distance */
			int16_t trigger_position;    /* segment the car must reach for it to start hopping: position less
			                                trigger_distance */
			uint8_t pad_5A[0x26];
			uint16_t hop_animation;      /* animation started when the car reaches trigger_position */
			uint16_t trigger_distance;   /* segments before its position at which it starts hopping, from the record */
			int16_t x_speed;             /* movement across the road each frame while it hops, from the record */
		} kangaroo;
		/* the unused viewer of kanji texts (kanji_text_viewer_update), which nothing starts */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t blink_count;  /* frames counted: every fourth writes an asterisk over the cursor's digit */
		} kanji_text_viewer;
		/* the lap time at the top right: lap_timer_update shows the running time, then each checkpoint's split for a
		   while */
		struct
		{
			uint8_t pad_02[0x8];
			uint8_t checkpoints;    /* checkpoints the screen's car had passed when last looked; a change shows the
			                           split */
			uint8_t pad_0B[0x5];
			uint16_t split_frames;  /* frames left of the split time shown, 180 at each checkpoint */
			uint8_t pad_12[0x6E];
			struct time_text text;  /* the lap time as drawn */
		} lap_timer;
		/* the race information on the cabinet LCD: started by lcd_race_info_start, run by lcd_race_info_update and
		   then lcd_race_info_finish; state 0 is the countdown, later the pages in turn */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t racer_count;   /* cars in the race, taken from the host record at the start; the Order page lists
			                          that many */
			uint8_t pad_0A[0x3];
			uint8_t page;          /* page shown: 0 time, 1 order, 2 speed, 3 maximum speed, 4 average speed */
			uint8_t page_step;     /* 0 the page's label is still to be written, 1 only its value is updated */
			uint8_t pad_0F[0x1];
			uint16_t frames;       /* frames of the Order page, bit 3 blinking the own car's number; at the goal,
			                          frames left of the average speed */
			uint16_t page_frames;  /* frames left of the page shown, 150 for each */
			uint8_t pad_14[0x4];
			uint32_t order_list;   /* the host record's race_order, the players' numbers in race order, read by the
			                          Order page */
		} lcd_race_info;
		/* the MANUAL TRANSMISSION panel of the transmission choice (manual_panel_show), started by
		   transmission_choice_run */
		struct
		{
			uint8_t pad_02[0x12];
			uint32_t choice;        /* the transmission_choice object that started it; its x and y slide the panel */
			uint32_t palette_list;  /* next palette in transmission_panel_palette_steps, moved on by step_palette
			                           while manual is picked */
			uint8_t pad_1C[0x4];
			int16_t x_offset;       /* no use by this name: the C uses the object's x_offset; the panel is drawn at
			                           this x less the choice's x */
			uint8_t pad_22[0x2];
			int16_t y_offset;       /* no use by this name: the C uses the object's y_offset; the panel is drawn at
			                           this y less the choice's y */
		} manual_panel;
		/* scenery that travels across the view once the car comes near (helicopters, birds, trains), run by
		   moving_scenery_update */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t draw_distance;     /* segments ahead of the car it may get and still be drawn; further than that
			                               it ends */
			uint8_t pad_12[0x6];
			uint32_t record;            /* its record in the program's data, a struct moving_scenery_record */
			int16_t position;           /* segment of the course it is at; road_speed is added each frame */
			uint8_t pad_1E[0x2];
			int16_t x_offset;           /* place across the road; x_speed is added each frame */
			uint8_t pad_22[0x2];
			int16_t y_offset;           /* height from the road, negative up; y_speed is added each frame */
			uint8_t pad_26[0xA];
			int16_t screen_x;           /* screen x from the middle where it was last drawn; it ends once this leaves
			                               the screen */
			uint8_t pad_32[0xD];
			int8_t side;                /* multiple of the road's half width added to x_offset when the draw mode
			                               measures from the road's edge */
			uint8_t pad_40[0x16];
			int16_t appear_position;    /* position less the draw distance; nothing reads it */
			int16_t trigger_position;   /* segment the view must pass before it starts to move and be drawn: position
			                               less trigger_distance */
			uint8_t pad_5A[0x26];
			uint16_t trigger_distance;  /* segments before its position at which it starts: the record's value plus
			                               16 */
			int16_t x_speed;            /* movement across the road each frame, from the record */
			int16_t y_speed;            /* change of height each frame, negative upward, from the record */
			int16_t road_speed;         /* segments it moves along the road each frame, from the record */
		} moving_scenery;
		/* the name entry after a course record: name_entry_update spins the drum in, takes the letters and stores
		   the record */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t open;           /* FF while the name is being entered, 0 once it ends: the drum's letters and the
			                           LCD end themselves then */
			uint8_t letter;         /* index 0-31 of the drum's letter under the pointer, from wheel_angle */
			uint8_t place;          /* place of the name the next character goes to, 0-2 */
			uint8_t pad_0C[0x1];
			uint8_t gas_step;       /* entering with the gas pedal: 0 waiting for it to be let up, 1 waiting for a
			                           press (START or the music button also enter) */
			uint8_t pad_0E[0x2];
			uint16_t timer;         /* frames (30ths) left: 600 to enter the name, then 60 with it shown before the
			                           record is stored */
			uint16_t spin_frames;   /* frames left of the drum's spin as it comes in, from 40 */
			uint8_t pad_14[0x18];
			uint16_t wheel_angle;   /* turn of the letter drum, 4096 a whole turn and 128 a letter; read by
			                           name_entry_letter_update */
			uint8_t pad_2E[0x6A];
			int8_t turn_steps;      /* frames left of the drum's turn to the next letter, 4 a letter; positive raises
			                           wheel_angle, negative lowers it, 0 none under way */
			int8_t turn_delay;      /* countdown to the next turn of the drum: less the turn rate each frame, 15
			                           again as a turn starts, 1 while nothing turns it */
			struct name_text name;  /* the name being entered and where it is drawn */
			struct time_text time;  /* the player's time and where it is drawn */
		} name_entry;
		/* the name entry on the cabinet LCD: name_entry_lcd_update writes the time once and the name every frame */
		struct
		{
			uint8_t pad_02[0x12];
			uint32_t name_entry;  /* the name entry object whose time, name and open it reads */
		} name_entry_lcd;
		/* a letter on the name entry's drum, one of 32: name_entry_letter_update places it in perspective by the
		   drum's turn */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t index;         /* which letter of the drum, 0-31; set by name_entry_update */
			uint8_t pad_0A[0x8];
			uint16_t spin_frames;  /* frames left of the letter's drop into place as the drum comes in, from 40 */
			uint32_t name_entry;   /* the name entry object whose open, wheel_angle and letter it reads */
			uint8_t pad_18[0x4];
			int32_t width_factor;  /* width of the letter against its height, in 256ths: from how far it is from 60
			                          degrees off the drum's front, where it is 0 */
			int32_t x_offset;      /* sideways place of the letter on the drum, from the sine of its angle; written,
			                          not read back */
			int32_t y_offset;      /* height of the letter before the perspective: from -5, 1 more a frame (lower on
			                          screen) while the drum comes in */
			int32_t depth;         /* how far back the letter is on the drum, minus the cosine of its angle; written,
			                          not read back */
			uint16_t angle;        /* the letter's own place round the drum, index * 128 of 4096 a turn */
		} name_entry_letter;
		/* animated scenery high over the road (fish, clouds), a row placed from the middle of the screen so it
		   ignores the bends */
		struct
		{
			uint8_t pad_02[0x5A];
			uint8_t screen_centered;  /* set to 255 before the row is set up; road_row_draw reads it */
		} overhead_scenery;
		/* palettes of the stage's scenery shown in turn: palette_cycle_update, started from
		   stage_background_object_lists; it ends when the background's palettes change again */
		struct
		{
			uint8_t pad_02[0xB];
			uint8_t running;          /* 0 while it has yet to see the background's palettes settled (screen
			                             background_fading), 1 once it has and is cycling */
			uint8_t pad_0E[0x2];
			uint16_t delay;           /* frames left before the cycle's time starts to run */
			uint16_t frames_left;     /* frames the cycle still lasts after its delay; 0 in the record means for good */
			uint16_t step_frames;     /* frames between one set of colours and the next */
			uint16_t step_countdown;  /* frames left until the next set of colours is queued */
			uint8_t pad_18[0x20];
			uint32_t palette_list;    /* the next step of its list of palette_cycle_step */
			uint8_t pad_3C[0x44];
			uint32_t data;            /* its palette_cycle_record in the program's data */
		} palette_cycle;
		/* a fade of 16 colours from one palette to another, started by start_palette_fade: palette_fade_prepare
		   takes a colour a frame, then palette_fade_step moves them */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t delay;                /* frames left until the next step; the first wait is staggered by
			                                 start_palette_fade */
			uint8_t pad_11[0x1];
			uint8_t period;               /* frames between two steps of the fade */
			uint8_t colours_left;         /* colours palette_fade_prepare still has to take, from 16 */
			uint8_t pad_14[0x4];
			uint32_t from;                /* next colour of the starting palette for palette_fade_prepare */
			uint32_t to;                  /* next colour of the target palette for palette_fade_prepare */
			uint32_t colour_place;        /* where in colours palette_fade_prepare puts the next colour */
			uint32_t difference_place;    /* where in differences palette_fade_prepare puts the next colour's three
			                                 values */
			uint16_t upload_length;       /* length of the fade's own colour block list, 8 for its one block; the C
			                                 holds it as upload.list.length */
			uint16_t upload_length_high;  /* upper half of that list's length, never written and so 0;
			                                 upload_palette_list reads it as length_high */
			uint32_t upload_colours;      /* colours of that list's block, the fade's own colours; the C holds it as
			                                 upload.entry.colours */
			uint16_t palette_offset;      /* where in the screen's palette the fade's colours go, in bytes; the C
			                                 holds it as upload.entry.place */
			uint16_t blocks;              /* how many 16-colour blocks from there get the same colours; the C holds
			                                 it as upload.entry.blocks */
			uint16_t colours[0x10];       /* the fade's 16 colours as they are now, queued for the palette after each
			                                 step */
			int8_t differences[0x30];     /* red, green and blue of each colour less the target's, counted to 0 by
			                                 one a step while the colour moves */
		} palette_fade;
		/* a car on the road behind the certificate: passing_car_update takes it along traffic_path from its last
		   step to its first; started by passing_traffic_update */
		struct
		{
			uint8_t pad_02[0xE];
			int16_t step;  /* step of traffic_path the car is at, counted down one a frame; the car ends past step 0 */
		} passing_car;
		/* the traffic behind the certificate: passing_traffic_start counts the path's steps, then
		   passing_traffic_update starts a passing car now and then */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t path_steps;  /* number of steps in traffic_path, given to each passing car as where it starts */
			uint8_t pad_0A[0x6];
			uint16_t wait;       /* frames left before another car can start, from 10 */
		} passing_traffic;
		/* the number of cars after the place at the bottom left (/2): place_count_update, which also passes place
		   changes to a place_number */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t place;    /* the screen's place last passed to the place_number object, 0 first */
			uint8_t pad_0A[0xA];
			uint32_t number;  /* the place_number object showing the screen's place */
		} place_count;
		/* the screen's place at the bottom left, big and blinking when it changes, then shrinking back:
		   place_number_update */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t place;        /* the screen's place, 0 first: picks the frame and the colour */
			uint8_t pad_0A[0x6];
			uint8_t frames;       /* frames left of the blink (40), then of the shrinking (8) */
			uint8_t pad_11[0x1];
			uint8_t blink_timer;  /* frames left until the next change of the blink, every 4 */
		} place_number;
		/* the screen's car object, run by player_car_update; its state: 0 set up, 1 countdown to the start, 2
		   driving, 3 time up, 4 after the goal, 5 crashing */
		struct
		{
			uint8_t pad_02[0xB];
			uint8_t step;                 /* step of the time up (state 3) or goal (state 4) sequence; cleared when
			                                 the state changes, also by time_left_display_update */
			uint16_t state_high;          /* cleared along with step, also by course.c and time_left_display_update;
			                                 nothing reads it */
			uint16_t timer;               /* task frames left of the start countdown or of the time up and goal
			                                 waits; the start's scenery, messages and LCD read the countdown */
			uint8_t pad_12[0xE];
			int32_t world_x;              /* the car's place in the world, x; at the start player_car_place_on_road
			                                 takes road_x from the value first put here */
			int32_t world_y;              /* the car's height in the world: the road's height under it plus
			                                 bounce_height, set by player_car_world_position */
			int32_t world_z;              /* the car's place in the world, z, set by player_car_world_position */
			uint16_t speed;               /* the car's speed, 136 to a km/h on the speedometer; player_car_drive
			                                 copies it here from the car record */
			int16_t sideways_speed;       /* speed across the road, added to road_x each frame: the road's turn, the
			                                 steering and any slide */
			uint8_t pad_30[0x11];
			uint8_t frame_time;           /* same bytes as the object's frame_time, used by that name: 0 once the
			                                 crash animation has ended */
			int8_t frame_countdown;       /* same bytes as the object's frame_countdown, used by that name: frames
			                                 left of the animation frame shown */
			uint8_t pad_43[0x25];
			union
			{
				uint16_t hit_other;   /* the traffic object hit (hit_kind 1), cleared on a car's hit; set by hits.c,
				                         read by player_car_update */
				uint16_t hit_player;  /* the player of the other car hit (hit_kind 2), set by
				                         player_car_check_car_hits; shares its place with hit_other */
			};
			uint8_t pad_6A[0x4];
			uint8_t hit_kind;             /* what the car hit: 0 scenery, 1 a traffic object, 2 another car, 3 a fork
			                                 sign; set by hits.c, read by player_car_update */
			uint8_t hit_guard;            /* frames left after a crash before the car can be hit again (flags bit 3);
			                                 set to 15 by player_car_crash_step */
			uint8_t pad_70[0x1C];
			uint16_t pitch;               /* the road's pitch of the starting segment, set at the race's set-up;
			                                 nothing reads it by this name */
			uint16_t heading;             /* the road's heading under the car (4096 a turn), set by
			                                 player_car_world_position and at the start */
			uint16_t previous_heading;    /* heading of the frame before; player_car_drive pushes the car across the
			                                 road by the turn between the two */
			uint8_t pad_92[0x2];
			int16_t acceleration;         /* the net force of engine, brake, slope and drag this frame; above 0 with
			                                 wheel_slip the wheelspin animation shows */
			int16_t steering;             /* the turn the wheel gives through the model's table, less at low speed:
			                                 -64 left to 64 right */
			uint8_t pad_98[0x8];
			int32_t view_target_x;        /* x of the point behind or ahead of the car that the view is set on; the
			                                 eye is placed back from it by player_car_place_view */
			int32_t view_target_y;        /* height of the point the view is set on, with view_rise added */
			int32_t view_target_z;        /* z of the point the view is set on */
			uint8_t pad_AC[0x4];
			uint16_t brake_force;         /* brake_pedal_curve's value for the brake pedal; player_car_move_view nods
			                                 for braking only when it is not 0 */
			uint16_t last_negated_speed;  /* the speed of the last frame, negated; player_car_move_view takes the
			                                 change of speed from it */
			int32_t previous_world_y;     /* world_y of the frame before; the view lags the car's rise or drop by the
			                                 difference */
			int16_t slide;                /* how far the cornering goes past the grip, scaled and signed, while
			                                 skidding; player_car_animate picks the skid picture by it */
			uint8_t pad_BA[0x6];
			uint32_t impact_speed;        /* the speed player_car_engine last worked out; player_car_update takes the
			                                 impact of a scenery hit from it */
			int32_t speed_change;         /* added to the speed each frame by the engine: set by a crash, dies away
			                                 in player_car_crash_step */
			int32_t bounce_height;        /* height of the car above the road while a crash bounces it */
			int16_t bounce_speed;         /* upward speed of the crash's bounce, added to bounce_height each frame
			                                 less gravity */
			int16_t sideways_push;        /* push across the road from a hit, added to road_x each frame and dying
			                                 away by push_decay */
			uint8_t gas;                  /* the gas pedal the car is driven with, 0-255: the screen's, or set by the
			                                 game in the demo, after the goal and in crashes */
			uint8_t brake;                /* the brake pedal the car is driven with, 0-255: the screen's, or set by
			                                 the game */
			uint8_t wheel;                /* the steering wheel the car is driven with, 0-255, 128 centred: the
			                                 screen's, or set by the game */
			uint8_t pad_D3[0x6];
			uint8_t view_height;          /* row 0-5 of the car's animations for how steeply the view looks down, set
			                                 by player_car_view_height; nothing reads it */
			uint8_t place;                /* the car's place as last seen (0 first); player_car_check_place sounds
			                                 its change, game_mode_play sets it too */
			uint8_t steer_frame;          /* frame of the car's body shown, 0-8: player_car_steer_frame moves it one
			                                 step a frame toward the steering's */
			uint8_t pad_DC[0x4];
			uint8_t rival_step;           /* step of player_car_move_view's rival view: 0 first check, 1 waiting for
			                                 a rival, 2 pulling the view back, 3 letting it return */
			uint8_t rival_near;           /* 0 no rival close, 255 a rival close; set by player_car_check_rivals */
			int16_t nod;                  /* the view's nod, -256 to 24, eased from the change of speed; copied to
			                                 view_shift_nod and view_pitch_nod */
			uint8_t rival_hold;           /* set to 30 when a rival comes close, counted down by
			                                 player_car_check_rivals, which clears rival_near only once it is 0 */
			uint8_t pad_E5[0xB];
			uint16_t stop_position;       /* segment where the car stops after the goal: where it was at the goal
			                                 plus the goal_stop's position */
			int16_t stop_x;               /* place across the road the car steers to after the goal */
			uint16_t stop_speed;          /* speed player_car_steer_to_stop eases the car toward; 0 once at
			                                 stop_position */
			uint8_t stop_wheel;           /* the wheel as player_car_steer_to_stop turns it step by step after the
			                                 goal */
			uint8_t stop_gas;             /* the gas pedal when the goal stop was set up; nothing reads it */
			uint8_t finished;             /* 0 racing, 255 past the goal: ends the catch-up in player_car_drive */
		} player_car;
		/* a covered wagon or sleigh behind its animals (pulled_vehicle_update), started by traffic_figure_start_team */
		struct
		{
			uint8_t pad_02[0x12];
			uint32_t leader;         /* the vehicle ahead of it in the team: it ends when that one has ended */
			uint32_t record;         /* its traffic_record, set by traffic_figure_start_team and read as
			                            traffic.record */
			uint8_t pad_1C[0x44];
			uint32_t hit_box;        /* unused by this name: its hit box is set and read as traffic.hit_box */
			uint8_t pad_64[0x20];
			uint16_t stop_distance;  /* segments before it starts to stop, copied from the vehicle ahead; counted as
			                            traffic.stop_distance */
		} pulled_vehicle;
		/* the scenery behind the road, run by race_background_update: it sets up the layer, loads and changes the
		   background over as the view turns, and scrolls it */
		struct
		{
			uint8_t pad_02[0xB];
			uint8_t change_step;         /* step (0-5) of a change of background, taken as the car's view turns away
			                                and back */
			uint8_t page_half;           /* block of tile pages the background uses: the screen's number, plus 2 in
			                                the other half; it toggles at each change */
			uint8_t background;          /* background shown or being changed to, index of the by-background tables;
			                                negative at the start means none */
			uint8_t pad_10[0x8];
			uint32_t scroll_x_address;   /* where the background layer's x scroll is written each frame */
			uint32_t scroll_y_address;   /* where the background layer's y scroll is written each frame */
			uint32_t page_word_address;  /* the background layer's tilemap_pages; the two background animations are
			                                handed it too */
			uint32_t tile_bank_address;  /* the background layer's tile bank */
			uint32_t next_page_words;    /* next of background_page_words to put in the layer's page word during a
			                                change */
			uint32_t page_list[0xA];     /* the tile pages to load, built from the background's list and closed by a
			                                negative page */
		} race_background;
		/* waits for the background's palette fades: started by race_background_fade_palettes,
		   race_background_fade_watch_update then clears screen background_fading */
		struct
		{
			uint8_t pad_02[0xE];
			uint32_t count;       /* number of fades kept in fades */
			uint32_t background;  /* the object that asked for the fades (race_background_update's); nothing reads it */
			uint8_t pad_18[0x68];
			uint32_t fades[0xA];  /* the palette_fade objects in the list's order; each is forgotten (NULL) once it
			                         has ended */
		} race_background_fade_watch;
		/* animation in the lower pages of the background: race_background_lower_animation_cycle, ends when a change
		   of background starts */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t delay;               /* frames left until the next picture, from 2 */
			uint8_t pad_11[0x1];
			uint8_t step;                /* index of background_lower_animation_page_pairs, 0-7, two on each time
			                                from the screen's number */
			uint8_t pad_13[0xD];
			uint32_t page_word_address;  /* the background layer's tilemap_pages, whose lower_pages it changes */
		} race_background_lower_animation;
		/* animation in the upper pages of the background: race_background_upper_animation_cycle, ends when a change
		   of background starts */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t delay;               /* frames left until the next picture, from 3 */
			uint8_t pad_11[0x1];
			uint8_t step;                /* index of background_upper_animation_page_pairs, 0-5, two on each time
			                                from the screen's number */
			uint8_t pad_13[0xD];
			uint32_t page_word_address;  /* the background layer's tilemap_pages, whose upper_pages it changes */
		} race_background_upper_animation;
		/* a car of the race as this screen sees it, its own or a rival's: race_car_draw draws it from the player's
		   race record; started by race_cars_start */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t player;                     /* player 0-7 the car belongs to; passed on to its gesture objects */
			uint8_t model;                      /* car model 0-7 the player chose */
			uint8_t pad_0B[0x23];
			uint8_t special_body;               /* not 0 while the body shown has no wheels: riders and sprays are
			                                       not drawn and the occupants appear */
			uint8_t pad_2F[0x51];
			uint32_t record;                    /* the player's race record the car is drawn from */
			uint16_t body_attributes;           /* sprite attributes of the body drawn this frame; when not mirrored
			                                       the two sprays swap their drawing order */
			uint8_t pad_86[0x2];
			uint32_t wheel_turn;                /* sum of the car's speed: one bit of it alternates the body palette
			                                       as the wheels turn; its highest byte keeps the last value of that
			                                       bit */
			uint16_t first_body_piece;          /* first body sprite of the model, from which the view is counted */
			uint16_t first_body_animation;      /* first body animation of the model, subtracted to look up
			                                       race_car_body_wheel_kinds */
			struct race_car_rider riders[0x2];  /* the driver (0) and the passenger (1) seated in the car */
			int16_t crash_text_y;               /* screen y the car had when the crash text appeared, where it stays */
			uint8_t crash_text_frames;          /* frames left of the crash text over the car, 30 at a hit */
			uint8_t crash_text_rise;            /* counter 0-7 running while the crash text shows; half of it is the
			                                       frame of the text's animation */
			uint16_t crash_text_animation;      /* animation of the text over the car: CRASH_TEXT, or another one
			                                       when the hit has no crash sound */
			uint16_t crash_text_palette;        /* palette of the crash text, one for each of the two texts */
			uint16_t tag_palette;               /* palette of the car's number tag */
			uint16_t tag_animation;             /* animation of the car's number tag, by its car number */
			uint8_t blink_counter;              /* counter of the frames drawn, which times the blinking of a rival's
			                                       number tag */
			uint8_t rival;                      /* 0 for the screen's own car, else the difference of the car numbers */
			uint8_t pad_BE[0x1];
			uint8_t hard_acceleration_frame;    /* frame 0-4 of the smoke of a hard acceleration; 0 when none is in
			                                       course */
			struct race_car_spray sprays[0x2];  /* the two sprays at the wheels: spray 2 (0) and spray 1 (1) */
			uint8_t pad_E0[0x1];
			uint8_t gesture_shown;              /* not 0 while a rider's gesture is shown: set on gaining a place,
			                                       cleared when the gesture ends or cannot be seen */
			uint8_t last_place;                 /* the racer's place when last looked, 0 first; gaining one starts
			                                       the gesture */
			uint8_t view;                       /* view the body is drawn from, the mirrored ones after the others:
			                                       picks riders' places and animations */
		} race_car;
		/* one of the two people of a race car, shown only while the car has a body without wheels:
		   race_car_occupant_update; started by race_cars_start */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t occupant;   /* who it is: the car model for the driver, model + 8 for the passenger */
			uint8_t body_back;  /* value given back to the car's special_body when the animation ends: 0 (passenger)
			                       restores the body, the driver's keeps it */
			uint8_t pad_0B[0x9];
			uint16_t car;       /* the race car object it comes out of */
		} race_car_occupant;
		/* the opening of a race: the view comes down from above the start line while its sounds play;
		   race_opening_update */
		struct
		{
			uint8_t pad_02[0xB];
			uint8_t sound_step;   /* step of the opening's sounds: 0 starts the list, 1 plays it, 2 over */
			uint8_t camera_step;  /* step of the view: 0 waits one frame, 1 comes down, 2 done */
			uint8_t pad_0F[0x1];
			uint8_t count;        /* frames counted of the opening's sounds */
			uint8_t pad_11[0x1];
			uint8_t next_count;   /* count at which the next sound plays */
			uint8_t pad_13[0x5];
			uint32_t sound_list;  /* the sound_cue whose sound plays next */
		} race_opening;
		/* the result at the end of a race with more than one racer: the screen car's place, and Winner or Loser
		   above it */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t frames;  /* frames left on screen, 240 at the start; Winner blinks by it */
		} race_result;
		/* the ranking of the attract mode: ranking_update shows the records of three courses in turn */
		struct
		{
			uint16_t course_over;   /* bit 13 is set for one frame when a course's time on screen ends; read by
			                           ranking_background_update to fade out */
			uint8_t pad_04[0xC];
			uint8_t courses_shown;  /* courses shown so far, 0-3; the ranking ends after the third */
			uint8_t pad_11[0x1];
			uint16_t frames_left;   /* frames left of the course on screen, from 60 */
		} ranking;
		/* the course's picture behind the ranking: ranking_background_update loads one for each course, fades it and
		   scrolls it */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t courses_shown;              /* the ranking's courses_shown as this picture was loaded; picks its
			                                       fades: 0 the first fade in, 3 the last fade out */
			uint8_t pad_11[0x3];
			uint32_t ranking;                   /* the ranking object whose courses_shown and course_over it reads */
			uint8_t pad_18[0x68];
			uint32_t tile_bank_address;         /* where the tile bank of the screen's first tilemap is written */
			uint32_t pages_address;             /* where the two words of page numbers of the screen's first tilemap
			                                       are written */
			uint32_t scroll_x_address;          /* where the first tilemap's x scroll is written; moved 3 pixels
			                                       every frame */
			uint32_t scroll_y_address;          /* where the first tilemap's y scroll is written */
			uint32_t zoom_x_address;            /* where the first tilemap's x zoom is written, 512 being 1:1 */
			uint32_t zoom_y_address;            /* where the first tilemap's y zoom is written, 512 being 1:1 */
			uint32_t zoom_center_x_address;     /* where the x of the first tilemap's zoom centre is written, set to
			                                       0 */
			uint32_t zoom_center_y_address;     /* where the y of the first tilemap's zoom centre is written, set to
			                                       0 */
			uint32_t cleared_scroll_x_address;  /* an x scroll that ranking_background_load sets to 0, before it
			                                       writes the picture's starting scroll */
			uint32_t cleared_scroll_y_address;  /* a y scroll that ranking_background_load sets to 0, before it
			                                       writes the picture's starting scroll */
			uint32_t second_scroll_x_address;   /* where the second tilemap's x scroll is written, set to 0 */
			uint32_t second_scroll_y_address;   /* where the second tilemap's y scroll is written, set to 0 */
			uint32_t page_list[0x5];            /* the picture's four tilemap pages with the screen's page numbers,
			                                       and the entry that closes the list; queued to be unpacked */
		} ranking_background;
		/* the scroll with the course's name on the ranking: ranking_course_banner_update draws it; started by
		   ranking_update */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t course;        /* course 0-9 whose name it shows */
			uint8_t pad_0A[0x6];
			uint16_t frames_left;  /* frames left on screen, from 90 */
			uint8_t pad_12[0x2];
			uint32_t ranking;      /* the ranking object that started it; not read back */
		} ranking_course_banner;
		/* the record line of a course on the ranking: ranking_record_start writes its text, starts a character
		   object for each place and ends */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t course;      /* course 0-9 whose record the line shows */
			uint8_t pad_0A[0x76];
			uint8_t text[0x10];  /* the three initials and a 0, then from place 4 the record's time as text; each
			                        character object reads one by its index */
		} ranking_record;
		/* the record holder's car under the line: ranking_record_car_update drives it in, turns it round and drives
		   it back off */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t course;        /* course 0-9, for the car model of its record */
			uint8_t pad_0A[0x6];
			uint16_t wait_frames;  /* frames left the car waits after turning round, from 15 */
		} ranking_record_car;
		/* one character of a ranking record line: ranking_record_character_update slides it in, colours it and
		   slides it out */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t index;            /* place of the character in the line, 0-10; also its depth layer */
			uint8_t course;           /* course 0-9 of the line, for the colour and for the car it starts */
			uint8_t pad_0B[0x5];
			uint8_t slide_steps;      /* steps of the slide in done, 32 pixels each, up to 7 */
			uint8_t pad_11[0x1];
			uint8_t colour_delay;     /* frames left before the character takes the colour of the record's car: index
			                             + 2 once in place */
			uint8_t pad_13[0x1];
			uint32_t ranking_record;  /* the record line object whose text holds the character */
			uint8_t pad_18[0x6A];
			uint16_t frames_left;     /* frames left before the character slides out, from 58 */
		} ranking_record_character;
		/* a rider of a race car who makes a gesture when the car gains a place: rider_gesture_update; started by
		   race_cars_start, two a car */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t rider;   /* which rider: the car model for the driver, model + 8 for the passenger */
			uint8_t model;   /* car model 0-7, to look up the seats' places */
			uint8_t player;  /* player 0-7 of the car, whose place is watched */
			uint8_t pad_0C[0x8];
			uint16_t car;    /* the race car object the gesture is drawn on */
		} rider_gesture;
		/* the two beeps of the rival warning, run by rival_alarm_update, started by rival_warning_update */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t frames;  /* task frames left until the second beep */
		} rival_alarm;
		/* the blinking RIVAL SEKKIN !! text, run by rival_warning_update, started by player_car_move_view */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t frames;  /* task frames left of the text's stretch shown (12) or hidden (6) */
			uint8_t pad_11[0x1];
			uint8_t blinks;  /* stretches with the text shown still to go, from 2 */
		} rival_warning;
		/* what walks across the road as the car comes near, such as the desert camels; run by road_crosser_update */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t draw_distance;       /* segments ahead of the car it may get and still be drawn; further than
			                                 that it ends */
			uint8_t pad_12[0x6];
			uint32_t record;              /* its record in the program's data, a struct road_crosser_record */
			int16_t position;             /* segment of the course it is at; goes up one each frame once it walks */
			uint8_t pad_1E[0x2];
			int16_t x_offset;             /* place across the road; x_speed is added each frame once it walks */
			uint8_t pad_22[0x2];
			int16_t y_offset;             /* height from the road, negative up; set only for the swordfish */
			int16_t y_offset_sign;        /* upper half of the swordfish's height, its sign; nothing reads it */
			uint8_t pad_28[0x8];
			int16_t screen_x;             /* screen x from the middle where it was last drawn; it ends once this
			                                 leaves the screen */
			uint8_t pad_32[0xD];
			int8_t side;                  /* multiple of the road's half width added to x_offset when the draw mode
			                                 measures from the road's edge */
			uint8_t pad_40[0x16];
			int16_t appear_position;      /* segment the view must pass before it is drawn: position less the draw
			                                 distance */
			int16_t trigger_position;     /* segment the car must reach for it to start walking: position less
			                                 trigger_distance */
			uint8_t pad_5A[0x26];
			uint16_t crossing_animation;  /* animation started when the car reaches trigger_position */
			uint16_t trigger_distance;    /* segments before its position at which it starts walking, from the record */
			int16_t x_speed;              /* movement across the road each frame while it walks, from the record */
		} road_crosser;
		/* the reader that starts the objects along the road from each stage's list, as the road is built; run by
		   road_object_stream_read */
		struct
		{
			uint8_t pad_02[0x7E];
			uint32_t stream;       /* next record of the list to read; at a fork, the record holding the lists of
			                          both branches */
			uint16_t stage_start;  /* segment the stage being read starts at, added to each record's position */
			uint8_t stage;         /* stage it waits on: the route's next one at a stage's end, or the one being
			                          built at a fork */
		} road_object_stream;
		/* a row of identical sprites along the road (scenery, signs): road_row_start sets it up from its record and
		   road_row_draw or its pair form draws it */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t spacing;            /* segments from one item of the row to the next */
			uint16_t count;              /* number of items in the row */
			uint8_t pad_14[0x4];
			uint32_t record;             /* its record in the program's data, a struct road_row_record */
			int16_t position;            /* segment of the course the row starts at */
			uint8_t pad_1E[0x2];
			int16_t x_offset;            /* place across the road, added to side times the road's half width */
			uint8_t pad_22[0x2];
			int16_t y_offset;            /* height from the road, negative up, scaled with distance */
			uint8_t pad_26[0x2];
			uint16_t position_fraction;  /* 128ths of a segment past position; the crash checks add it to each item's
			                                place along the road */
			uint8_t pad_2A[0x15];
			int8_t side;                 /* multiple of the road's half width added to x_offset: which side of the
			                                road the row stands on */
			uint8_t pad_40[0x5];
			uint8_t size_table;          /* which of the size lists road_row_draw picks the sprite sizes from */
			uint8_t pad_46[0x10];
			int16_t first_position;      /* segment of the first item; the drawing moves it up past the items left
			                                behind */
			int16_t end_position;        /* segment just past the last item; the object ends once the view reaches it */
			uint8_t pad_5A[0x2];
			uint8_t screen_centered;     /* not 0: road_row_draw places the items from the screen's middle, without
			                                the road's bend */
			uint8_t pad_5D[0x3];
			uint32_t hit_box;            /* box of each item in the record, a struct item_hit_box, read by the crash
			                                checks */
		} road_row;
		/* the road of the race, run by road_surface_update: it works out the road's lines each frame, picks its tile
		   pages and acts on the road's events */
		struct
		{
			uint8_t pad_02[0x8];
			uint8_t first_tiles_flag;       /* 0 off, all bits set on: toggled by road events 1 and 3; on starts a
			                                   road_tiles_change, off makes it change the tiles back */
			uint8_t second_tiles_flag;      /* 0 off, all bits set on: toggled by road events 2 and 3; on starts a
			                                   road_tiles_change, off makes it change the tiles back */
			uint8_t pad_0C[0x1];
			uint8_t page_set;               /* set of road tile pages shown (3-5): the stage's at the start, then
			                                   segment_page_set after a stretch where that is 0 */
			uint8_t segment_page_set;       /* width code of the first segment in view; 0 starts the road's palette
			                                   fades, the next value not 0 becomes page_set */
			uint8_t points_buffer;          /* which half of screen road_buffer this frame's road points go into,
			                                   changed for each set of lines */
			uint16_t near_scroll;           /* line scroll of the bottom line of the road; picks which of the page
			                                   set's five page words is shown */
			uint8_t event;                  /* road event of the first segment in view: 1-3 toggle the tile flags, 4
			                                   and 5 change the background, 0 nothing */
			uint8_t last_event;             /* road event already seen; a new one is acted on only when it differs */
			uint16_t segment;               /* number of the first segment in view that has a scale, from the car's
			                                   window_segment */
			uint16_t last_segment;          /* highest segment reached; events are looked at only when segment passes
			                                   it */
			uint8_t page_table[0x3C];       /* page numbers, four to a page word, five words for each page set 3-5;
			                                   road_tiles_change_update rewrites the even or odd bytes */
			uint32_t page_register;         /* where the road layer's two halves of the page word are written each
			                                   frame */
			uint32_t line_scroll_table;     /* the road layer's line scroll table, where each line's x is written */
			uint32_t line_select_table;     /* the road layer's line select table, where each line's depth and stripe
			                                   are written */
			uint32_t skipped_line;          /* screen line of the nearest road point when it is above the bottom: the
			                                   lines below are filled afterwards; 0 none */
			uint32_t skipped_x;             /* x of the road at that nearest point, where filling the lines below
			                                   starts */
			uint32_t skipped_depth;         /* depth of the road at that nearest point, where filling the lines below
			                                   starts */
			uint32_t skipped_x_step;        /* x added for each line filled going down, in 4096ths */
			uint32_t skipped_depth_step;    /* depth added for each line filled going down, in 4096ths */
			uint32_t skipped_scroll_place;  /* where in the line scroll table the lines still to fill begin */
			uint32_t skipped_select_place;  /* where in the line select table the lines still to fill begin */
			uint32_t skipped_stripe;        /* stripe value (0 or 256) added to the depth of the lines filled
			                                   afterwards */
			uint8_t event_delay;            /* new segments left, from 30 at the start, before road events are acted
			                                   on */
		} road_surface;
		/* changes the road's tiles for a stretch and back: road_tiles_change_update, started by road_surface when
		   one of its two tile flags turns on */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t table_half;          /* which bytes of the road's page_table it rewrites: 0 the even ones (first
			                                flag), 1 the odd ones (second flag) */
			uint8_t page_set;            /* the road's page_set when this change, or the change back, began */
			uint8_t pad_0B[0x5];
			uint8_t step;                /* the page being copied (0-3); while the other look is copied in, the
			                                frames left, from 16 */
			uint8_t pad_11[0x1];
			uint8_t pages_left;          /* tile pages still to copy, from 4, one a frame */
			uint8_t pad_13[0x1];
			uint32_t road;               /* the road_surface object whose page_set and page_table it uses */
			uint32_t source_pages[0x4];  /* video places of the four tile pages being copied from */
			uint32_t target_pages[0x4];  /* video places of the screen's four spare tile pages being copied to */
			uint32_t data;               /* page numbers and page_table bytes: road_tiles_change_first_data or
			                                road_tiles_change_second_data */
			uint32_t flag;               /* the road's tile flag it follows: when that is 0 the tiles are changed
			                                back */
		} road_tiles_change;
		/* the map of the route after the race: route_map_update shows it, drives the player's car along the legs,
		   zooms out and shows the whole route */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t first_branch;                       /* direction taken at the first fork (0 left, 1 right): the
			                                               side of the map the route goes to */
			uint8_t pad_0A[0x1];
			uint8_t last_leg_progress;                  /* how far the car got along the leg where the race ended, as
			                                               a picture of that leg's red line; given to each leg */
			uint8_t pad_0C[0x4];
			uint8_t timer;                              /* frames left of the current wait or zoom step */
			int8_t leg_frames;                          /* frames left of the leg the car is driving on the map */
			uint8_t first_legs_left;                    /* first halves of stages after a fork still to drive, from
			                                               screen current_stage_level; 0 cuts the next one short */
			uint8_t checkpoint_legs_left;               /* legs that end at a fork still to drive, from the car's
			                                               forks_taken; 0 cuts the next one short */
			uint8_t pad_14[0x4];
			uint32_t sea_colour_address;                /* palette entry of the sea, whose colour route_map_update
			                                               changes */
			uint8_t pad_1C[0xC];
			uint32_t stage;                             /* stage the car is driving on the map: 0 at the start, 1
			                                               more at each fork reached, up to 6 */
			uint8_t pad_2C[0x54];
			uint32_t pages_address;                     /* where the two words of page numbers of the first tilemap
			                                               (the route map) are written */
			uint32_t scroll_x_address;                  /* where the first tilemap's x scroll is written */
			uint32_t scroll_y_address;                  /* where the first tilemap's y scroll is written */
			uint32_t zoom_x_address;                    /* where the first tilemap's x zoom is written, 512 being 1:1 */
			uint32_t zoom_y_address;                    /* where the first tilemap's y zoom is written, 512 being 1:1 */
			uint32_t zoom_center_x_address;             /* where the x of the first tilemap's zoom centre is written */
			uint32_t zoom_center_y_address;             /* where the y of the first tilemap's zoom centre is written */
			uint32_t register_scroll_x_address;         /* a second place the first tilemap's x scroll is written to,
			                                               the same value from the close-up map on */
			uint32_t register_scroll_y_address;         /* a second place the first tilemap's y scroll is written to */
			uint32_t tile_bank_address;                 /* where the first tilemap's tile bank is set; kept, not
			                                               written through by the route map */
			uint32_t second_pages_address;              /* where the two words of page numbers of the second tilemap
			                                               (the world) are written */
			uint32_t second_scroll_x_address;           /* where the second tilemap's x scroll is written */
			uint32_t second_scroll_y_address;           /* where the second tilemap's y scroll is written */
			uint32_t second_register_scroll_x_address;  /* a second place the second tilemap's x scroll is written to */
			uint32_t second_register_scroll_y_address;  /* a second place the second tilemap's y scroll is written to */
			uint32_t second_tile_bank_address;          /* where the second tilemap's tile bank is set; kept, not
			                                               written through by the route map */
		} route_map;
		/* the player's car on the close-up route map: route_map_car_update drives it up from the start, then turns
		   it as the map scrolls under it */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t model;       /* car model, which picks the car's animation and palette */
			uint8_t pad_0A[0xA];
			uint32_t route_map;  /* the route map object whose stage it watches */
		} route_map_car;
		/* a sign on the map after the race: route_map_checkpoint_show puts a C.P at the start of a leg or the FINISH
		   at the goal; started by route_map_leg_show */
		struct
		{
			uint8_t pad_02[0x8];
			uint8_t kind;    /* which sign: 0 C.P, 1 FINISH */
			uint8_t pad_0B[0x5];
			uint16_t blink;  /* counted down each frame; the FINISH sign shows 4 frames of every 8 */
			uint8_t pad_12[0x2];
			uint32_t leg;    /* the leg object the sign is placed by */
		} route_map_checkpoint;
		/* the WEST BOUND / EAST BOUND sign under the map after the race: route_map_direction_sign_show raises it and
		   cycles its colours */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t colour_timer;   /* counts frames; the palette moves on every 4, through four */
			uint8_t pad_11[0xAF];
			uint16_t palette_base;  /* first of the four palettes the sign cycles through */
		} route_map_direction_sign;
		/* one of the 32 animated pictures on the close-up route map (people, animals, vehicles):
		   route_map_landmark_update moves it with the map */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t index_then_half_rate;  /* at start which picture, 0-31; then the record's half_rate: not 0 draws
			                                  and animates it every other frame */
			uint8_t pad_0A[0x6];
			uint8_t toggle;                /* switches between 0 and 1 each frame for a half rate picture, drawn on 0 */
			uint8_t pad_11[0x3];
			uint32_t route_map;            /* the route map object whose place the picture follows */
			uint8_t pad_18[0x6C];
			int16_t x_offset;              /* x of the picture from the route map's place, in pixels */
			uint8_t pad_86[0x2];
			int16_t y_offset;              /* y of the picture from the route map's place, in pixels */
		} route_map_landmark;
		/* a leg of the route driven, a red line on the map after the race: route_map_leg_show sets it up and draws
		   it; one per leg, started by route_map_update */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t leg;       /* which leg: 0 start to first fork, 1 from the first fork, 2-5 from the branch taken
			                      at each later one */
			uint8_t progress;  /* picture of the red line the car's leg stops at, the route map's last_leg_progress;
			                      only the leg where the race ended uses it */
			uint8_t pad_0B[0x9];
			uint32_t map;      /* the route map object whose stage and first_branch it reads */
		} route_map_leg;
		/* the player's car where the red line stops on the map after the race: route_map_leg_car_show places it by
		   its leg */
		struct
		{
			uint8_t pad_02[0x12];
			uint32_t leg;  /* the leg object whose leg number and progress place the car */
		} route_map_leg_car;
		/* a sign on the close-up route map: route_map_sign_update shows C.P where a fork was reached and FINISH at
		   the goal */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t kind;        /* which sign: 0 C.P, 1 FINISH */
			uint8_t pad_0A[0x6];
			uint16_t blink;      /* counted down each frame; the FINISH sign shows 4 frames of every 8 */
			uint8_t pad_12[0x2];
			uint32_t route_map;  /* the route map object whose place the sign follows */
			uint8_t pad_18[0x6C];
			int16_t x_offset;    /* x of the sign from the route map's place, in pixels */
			uint8_t pad_86[0x2];
			int16_t y_offset;    /* y of the sign from the route map's place, in pixels */
		} route_map_sign;
		/* JUST A MOMENT PLEASE over the map after the race: route_map_wait_banner_show waits, grows it and then
		   blinks it */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t timer;  /* frame counter of the current step: counts up to 32 before the banner shows, then down
			                   through its growth, its shown and its hidden time */
		} route_map_wait_banner;
		/* Santa's sleigh and reindeer flying back and forth over a goal, run by santa_sleigh_update */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t draw_distance;    /* the screen's draw distance in segments when it was set up; nothing reads it */
			uint8_t sound_countdown;   /* frames until its sound plays again: 10 at first, then 15 */
			uint8_t pad_13[0x5];
			uint32_t record;           /* its record in the program's data, a struct santa_sleigh_record */
			int16_t position;          /* segment of the course it flies at */
			uint8_t pad_1E[0x2];
			int16_t x_offset;          /* place across the road; x_speed is added on the way out and taken off on the
			                              way back */
			uint8_t pad_22[0x2];
			int16_t y_offset;          /* height from the road, negative up */
			uint8_t pad_26[0xA];
			int16_t screen_x;          /* screen x from the middle where it was last drawn; it turns round when this
			                              passes a turning point */
			uint8_t pad_32[0xD];
			int8_t side;               /* multiple of the road's half width added to x_offset when the draw mode
			                              measures from the road's edge */
			uint8_t pad_40[0x16];
			int16_t appear_position;   /* segment the view must pass before it is drawn: position less the draw
			                              distance */
			int16_t trigger_position;  /* segment 100 before its position; nothing reads it */
			uint8_t pad_5A[0x28];
			int16_t x_speed;           /* movement across the road each frame, from the record */
			uint16_t sound;            /* number of the sound it asks for as it flies, from the record */
		} santa_sleigh;
		/* the heading To Select A Car of the car select (select_car_heading_show), started by car_select_run; it
		   blinks */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t timer;       /* frames left of the heading shown (20) or hidden (10) */
			uint8_t pad_12[0x2];
			uint32_t car_select;  /* the car select object, read for car_chosen; handed on to the instruction pieces */
		} select_car_heading;
		/* a piece of the instructions under the heading (select_instruction_show), started by
		   select_car_heading_show */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t timer;            /* frames left of the rise over the transmission choice, 16 at 2 pixels a
			                              frame */
			uint8_t pad_12[0x2];
			uint32_t car_select;       /* the car select object, read for car_chosen and transmission_chosen */
			uint16_t piece_animation;  /* animation of the piece, from select_instruction_pieces */
		} select_instruction;
		/* the blinking hint to shift up at the bottom centre: shift_up_hint_update, started by gear_indicator_update */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t gear;        /* gear the car was in when the hint started; shifting ends it */
			uint8_t pad_0A[0x6];
			uint8_t blink;       /* frame count of the blink: hidden 4 frames of every 8 */
			uint8_t pad_11[0x3];
			uint32_t indicator;  /* the gear indicator object that started the hint, so that it may start another */
		} shift_up_hint;
		/* a song title on the screen: slides in from the right, stays and slides out to the left (song_title_show),
		   started by start_song_title */
		struct
		{
			uint8_t pad_02[0xB];
			uint8_t colour_step;  /* frames drawn; half of it, 0-7 round and round, picks the colour in
			                         song_title_colours */
			uint8_t pad_0E[0x2];
			int16_t time_left;    /* frames the title still stays once in place, from 60; car_radio_show_title sets 0
			                         to send it away */
			uint16_t speed;       /* pixels a frame of the slide: falls from 20 as the title comes in, grows as it
			                         leaves */
			uint8_t pad_14[0x4];
			uint32_t text;        /* the title's text, from its record; drawn every frame */
			uint8_t pad_1C[0x4];
			int16_t slide;        /* pixels right of x the title is drawn at: from 210 down to 0, then negative as it
			                         leaves */
			uint16_t y;           /* screen line the title is drawn at, 200 */
		} song_title;
		/* a row of animated scenery at a goal that repeats a sound, run by sounding_scenery_update */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t spacing;         /* segments from one item of the row to the next */
			uint16_t count;           /* number of items in the row */
			uint8_t pad_14[0x4];
			uint32_t record;          /* its record in the program's data, a struct sounding_scenery_record */
			int16_t position;         /* segment of the course the row starts at */
			uint8_t pad_1E[0x2];
			int16_t x_offset;         /* place across the road, added to side times the road's half width */
			uint8_t pad_22[0x2];
			int16_t y_offset;         /* height from the road, negative up, scaled with distance */
			uint8_t pad_26[0x19];
			int8_t side;              /* multiple of the road's half width added to x_offset: which side of the road
			                             the row stands on */
			uint8_t pad_40[0x5];
			uint8_t size_table;       /* which of the size lists road_row_draw picks the sprite sizes from */
			uint8_t pad_46[0x10];
			int16_t first_position;   /* segment of the first item; road_row_draw moves it up past the items left
			                             behind */
			int16_t end_position;     /* segment just past the last item; the object ends once the view reaches it */
			uint8_t pad_5A[0x6];
			uint32_t sound_entry;     /* points at the sound number of the record, where a plain row keeps its hit
			                             box; nothing reads it */
			uint8_t pad_64[0x1C];
			uint16_t sound;           /* number of the sound repeated, from the record */
			uint8_t sound_countdown;  /* frames until the sound plays again, counted down from 60 */
		} sounding_scenery;
		/* the speed in km/h at the bottom right: speedometer_update */
		struct
		{
			uint8_t pad_02[0x1E];
			uint16_t units_x;   /* screen x of the units digit; the others go to its left, 8 pixels each */
			uint8_t pad_22[0x2];
			uint16_t digits_y;  /* screen y of the speed's digits */
		} speedometer;
		/* the flag of one more player on a car that has one (stacked_choice_flag_start, then
		   stacked_choice_flag_follow) */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t player;   /* no use by this name: set as the object's number; choice_flag_number_start reads it
			                     as choice_flag.player */
			uint8_t car;      /* no use by this name: the C uses the object's car, the chosen car model, for the
			                     flag's palette */
			uint8_t pad_0B[0x7];
			uint8_t visible;  /* the visible of the flag below, copied while that one is drawn; the flag above and
			                     its number read it as choice_flag.visible */
			uint8_t pad_13[0x1];
			uint32_t below;   /* the flag under this one, which it is drawn above */
		} stacked_choice_flag;
		/* watches the controls for a secret code during the car presentation and shows the staff credits
		   (staff_credits_code_watch and _show) */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t controls_held;  /* controls on last frame: bit 0 shift up, 1 shift down, 2 wheel right, 3 wheel
			                           left, 4 brake, 5 gas */
			uint8_t pad_0A[0x6];
			uint16_t frames_left;   /* frames the staff credits are still shown, from 1200 */
			uint8_t pad_12[0x2];
			uint32_t presentation;  /* the car presentation object that started it, whose timer the code lengthens */
			uint32_t code_place;    /* the control of staff_credits_code_sequence expected next */
		} staff_credits_code;
		/* the sounds near the end of a stage, then one on passing the checkpoint or goal that depends on leading:
		   stage_end_sounds_update */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t stage;        /* stages the car had counted when the object started; a change means the end was
			                         passed */
			uint8_t pad_0A[0x6];
			uint8_t countdown;    /* frames left until the next sound */
			uint8_t pad_11[0x7];
			uint32_t sound_list;  /* the sound_cue whose sound plays next */
		} stage_end_sounds;
		/* the start of a stage's road (stage_entry_update); no use by this name */
		struct
		{
			uint8_t pad_02[0x1A];
			int16_t position;  /* unused by this name: the same bytes as object.position */
		} stage_entry;
		/* a line of the player's place at a stage on the route map, with two players or more: stage_result_line_draw
		   writes it every frame */
		struct
		{
			uint8_t pad_02[0x8];
			uint8_t last;            /* 1 on the line of the stage where the race ended: it says Retire, or the final
			                            place after RESULT */
			uint8_t pad_0B[0x15];
			uint32_t place_address;  /* the player's entry of screen places, the final place drawn big on the RESULT
			                            line */
			uint8_t pad_24[0x4];
			uint32_t stage;          /* row of the line, 0-5: PRESTG, STAGE1-4, RESULT; set by route_map_update */
		} stage_result_line;
		/* the balloons let go over the start line as the race starts, run by start_balloon_update */
		struct
		{
			uint8_t pad_02[0x10];
			uint16_t rise_speed;  /* goes up one each frame once let go; half of it lifts the balloon that frame */
			uint8_t pad_14[0x4];
			uint32_t record;      /* its record in the program's data, a struct start_balloon_record */
			int16_t position;     /* segment of the course it is over */
			uint8_t pad_1E[0x2];
			int16_t x_offset;     /* place across the road; grows by 8 each frame as it drifts */
			uint8_t pad_22[0x2];
			int16_t y_offset;     /* height from the road, negative up; falls as it rises, and it ends when it is
			                         very high */
			uint8_t pad_26[0x19];
			int8_t side;          /* side of the road from the record; the way it is drawn does not read it */
		} start_balloon;
		/* the man at the start line who waves the chequered flag as the race starts, run by start_flagman_update */
		struct
		{
			uint8_t pad_02[0x16];
			uint32_t record;        /* its record in the program's data, a struct flagman_record */
			int16_t position;       /* segment of the course he stands at; he ends when the car reaches it */
			uint8_t pad_1E[0x2];
			int16_t x_offset;       /* place across the road from its centre, scaled with distance */
			uint8_t pad_22[0x2];
			int16_t y_offset;       /* height from the road, negative up, scaled with distance */
			uint8_t pad_26[0x19];
			int8_t side;            /* side of the road from the record; the way he is drawn does not read it */
			uint8_t pad_40[0x40];
			uint16_t go_animation;  /* animation started when the countdown to the start runs out, the flag waving */
		} start_flagman;
		/* the START banner and its two posts with the signal lights, run by start_gate_update */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t spacing;        /* segments from one item to the next, from the record; gives end_position */
			uint16_t count;          /* number of items, from the record; gives end_position */
			uint8_t pad_14[0x4];
			uint32_t record;         /* its record in the program's data, a struct start_gate_record */
			int16_t position;        /* segment of the course it stands at */
			uint8_t pad_1E[0x2];
			int16_t x_offset;        /* place across the road, from the record */
			uint8_t pad_22[0x2];
			int16_t y_offset;        /* height from the road, negative up, from the record */
			uint8_t pad_26[0x19];
			int8_t side;             /* multiple of the road's half width added to x_offset when the draw mode or the
			                            crash check measures from the road's edge */
			uint8_t pad_40[0x16];
			int16_t first_position;  /* segment it starts at, kept as a row does for the crash check */
			int16_t end_position;    /* segment just past its last item, kept as a row does for the crash check */
			uint8_t pad_5A[0x6];
			uint32_t hit_box;        /* box in the record, a struct item_hit_box, for the crash check */
		} start_gate;
		/* the start's messages in the middle of the screen (car number, Ready, Go): start_message_update */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t frames;  /* frames Go stays on screen, 30 */
		} start_message;
		/* any object whose colours cycle through a list of palettes with step_palette */
		struct
		{
			uint8_t pad_02[0x16];
			uint32_t palette_list;  /* next entry of the list of palettes; step_palette takes it and moves on */
		} step_palette;
		/* fades the stage's colours toward evening after a wait: sunset_fade_start starts the palette fades,
		   sunset_fade_wait waits for them */
		struct
		{
			uint8_t pad_02[0xE];
			uint32_t count;       /* frames left of the wait; then the number of fades kept in fades */
			uint8_t pad_14[0x4];
			uint32_t fades[0x8];  /* the palette_fade objects in the list's order, NULL once ended; a list of nine
			                         puts its last over fade_list, already read by then */
			uint32_t fade_list;   /* the palette fades to start after the wait */
			uint8_t pad_3C[0x44];
			uint32_t data;        /* its sunset_fade_record in the program's data */
		} sunset_fade;
		/* the helicopter over stage 4's waterfalls (swooping_helicopter_update): comes in sight, dives, then flies
		   off; ends once reached, too far ahead or off the screen */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t draw_distance;     /* segments ahead of the car's view within which it is drawn */
			uint8_t dive_countdown;     /* frames left of the dive */
			uint8_t pad_13[0x5];
			uint32_t record;            /* the object's parameter from the stream; the record is read through the
			                               pointer kept for it */
			int16_t position;           /* segment of the course it stands at, moved on by road_speed */
			uint8_t pad_1E[0x2];
			int16_t x_offset;           /* across the road from its place there, moved by x_speed */
			uint8_t pad_22[0x2];
			int16_t y_offset;           /* height over the road, negative upward; moved by dive_y_speed, then by
			                               y_speed */
			uint8_t pad_26[0xA];
			int16_t screen_x;           /* screen x from the middle where draw_object placed it; past -240 or 304 it
			                               ends */
			uint8_t pad_32[0xD];
			int8_t side;                /* road edge (-1, 0, 1) x_offset counts from, for the draw modes that measure
			                               from the edge */
			uint8_t pad_40[0x16];
			int16_t appear_position;    /* position less the draw distance; stored, never read */
			int16_t trigger_position;   /* segment the car's view has to pass for the dive to start */
			uint8_t pad_5A[0x26];
			uint16_t trigger_distance;  /* segments before its position of trigger_position: the record's value plus
			                               16 */
			int16_t x_speed;            /* added to x_offset each frame after the dive */
			int16_t y_speed;            /* added to y_offset each frame after the dive */
			int16_t road_speed;         /* segments added to position each frame it flies */
			uint8_t dive_frames;        /* frames the dive lasts */
			uint8_t pad_89[0x1];
			int16_t dive_y_speed;       /* added to y_offset each frame of the dive, positive downward */
		} swooping_helicopter;
		/* the three digits of the time left at the top centre, set up by time_digits_start and drawn by
		   time_digits_draw */
		struct
		{
			uint8_t pad_02[0x1E];
			uint16_t units_x;               /* screen x of the units digit; the others go to its left, 18 pixels each */
			uint8_t pad_22[0x5E];
			struct time_digit digits[0x3];  /* each digit's value and its flip as it changes: 0 the units, 1 the
			                                   tens, 2 the hundreds */
		} time_digits;
		/* the palm trees at the right of the logo's board: grow in, then sway when the logo shines
		   (title_board_palms_update) */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t frames;  /* frames left of growing in */
		} title_board_palms;
		/* one of the eight cars driving past at the bottom of the title, with its driver and passenger
		   (title_car_drive) */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t index;     /* which of the eight cars (0-7): its entry of title_car_records; set by
			                      title_screen_update */
			uint8_t pad_0A[0x6];
			uint16_t frames;   /* frames driven; on odd ones the car is drawn a line up, and its riders with it */
			uint8_t pad_12[0xE];
			int16_t position;  /* x along the strip the screens share, 4096 wide, wrapping */
			uint8_t pad_22[0x2];
			uint16_t rest_y;   /* the car's y, kept while it is drawn bobbed up a line */
			uint8_t pad_26[0x6];
			uint16_t speed;    /* pixels the car drives each frame, from its record */
		} title_car;
		/* the driver of a title car: title_car_driver_update sets up his picture, title_rider_draw draws him on the
		   car */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t model;     /* car model 0-7 of the car he rides, set by title_car_drive */
			uint8_t pad_0A[0x6];
			int16_t x_offset;  /* pixels from the car's x to the driver */
			int16_t y_offset;  /* pixels from the car's y to the driver */
			uint32_t car;      /* the title car object he rides, set by title_car_drive */
		} title_car_driver;
		/* the passenger of a title car: title_car_passenger_update sets up her picture, title_rider_draw draws her
		   on the car */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t model;     /* car model 0-7 of the car she rides, set by title_car_drive */
			uint8_t pad_0A[0x6];
			int16_t x_offset;  /* pixels from the car's x to the passenger */
			int16_t y_offset;  /* pixels from the car's y to the passenger */
			uint32_t car;      /* the title car object she rides, set by title_car_drive */
		} title_car_passenger;
		/* the OutRunners logo of the title: slides in, starts the pictures around it, flashes and then shines
		   (title_logo_update) */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t frames;         /* frames left of the slide in from the right, then of the flash */
			uint8_t pad_11[0x6F];
			uint32_t palette_list;  /* next palette of the flash, in title_logo_flash_palettes */
		} title_logo;
		/* a small car racing along one of the lines across the logo, started by title_screen_update
		   (title_logo_car_update) */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t index;  /* which of the three lines it runs on (0-2); car 0 makes the logo shine as it arrives */
			uint8_t pad_0A[0x6];
			uint8_t delay;  /* frames before the car appears: 1, 5 or 9 by index */
		} title_logo_car;
		/* the cyan copy of the logo that slides in from the left, flashes and ends (title_logo_copy_update) */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t frames;         /* frames left of the slide in, then of the flash */
			uint8_t pad_11[0x6F];
			uint32_t palette_list;  /* next palette of the flash, in title_logo_copy_flash_palettes */
		} title_logo_copy;
		/* one of the three thin lines across the logo: slides in from the left, then shines with the logo
		   (title_logo_stripe_update) */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t index;   /* which of the three lines (0-2), set by title_screen_update */
			uint8_t pad_0A[0x6];
			uint8_t frames;  /* frames left of the wait (1, 5 or 9 by index), then of the slide in */
		} title_logo_stripe;
		/* a palm tree passing the title from right to left, started by title_screen_start_palms
		   (title_palm_tree_update) */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t near_or_far;  /* 0 a near tree (full size, fast), 1 a far one (small, slower); set by
			                         title_screen_start_palms */
		} title_palm_tree;
		/* a still picture of the title, started by title_logo_update and drawn by title_picture_draw */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t index;  /* which entry of title_pictures: 0 the SEGA 1992 copyright, 1 the board behind the logo,
			                   2 the SEGA logo */
		} title_picture;
		/* the view of a title car's driver or passenger that title_rider_draw uses to draw either on the car */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t model;     /* car model 0-7, which picks the rider's size in title_rider_scales */
			uint8_t pad_0A[0x6];
			int16_t x_offset;  /* pixels from the car's x to the rider, set by the driver's or passenger's set-up */
			int16_t y_offset;  /* pixels from the car's y to the rider, set by the driver's or passenger's set-up */
			uint32_t car;      /* the title car object the rider is drawn on */
		} title_rider;
		/* the title's director: title_screen_update sets up the background and starts the cars, logo and palm trees,
		   and scrolls the tilemaps */
		struct
		{
			uint8_t pad_02[0xE];
			uint16_t frames;                    /* frames left before the logo appears (from 45), then frames since,
			                                       compared with wave_times */
			uint16_t palm_frames;               /* frame count of the palm trees: a near one every 8th frame, else a
			                                       far one on even frames */
			uint8_t pad_14[0x6C];
			uint32_t wave_times;                /* next entry of title_logo_car_wave_frames, the frame at which three
			                                       more logo cars start */
			uint32_t tile_bank_address;         /* where the first tilemap's tile bank is set for this screen; kept
			                                       by the title but not read */
			uint32_t pages_address;             /* where the first tilemap's pages are set for this screen; kept by
			                                       the title but not read */
			uint32_t scroll_x_address;          /* where the first tilemap's x scroll is set for this screen; the
			                                       title moves it 8 a frame */
			uint32_t scroll_y_address;          /* where the first tilemap's y scroll is set for this screen; written
			                                       once at the start */
			uint32_t second_tile_bank_address;  /* where the second tilemap's tile bank is set for this screen; kept
			                                       by the title but not read */
			uint32_t second_pages_address;      /* where the second tilemap's pages are set for this screen; kept by
			                                       the title but not read */
			uint32_t second_scroll_x_address;   /* where the second tilemap's x scroll is set for this screen; the
			                                       title moves it 20 a frame */
			uint32_t second_scroll_y_address;   /* where the second tilemap's y scroll is set for this screen;
			                                       written once at the start */
		} title_screen;
		/* one of the two seagulls over the title: flies up out of the logo, then circles in a figure of eight
		   (title_seagull_fly) */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t index;     /* which of the two seagulls (0, 1): its starting place and half a turn of phase */
			uint8_t pad_0A[0x6];
			uint8_t frames;    /* frames left of the flight out of the logo */
			uint8_t pad_11[0x77];
			int16_t x_angle;   /* phase of the sideways swing, 4096 a turn, 32 more each frame */
			uint8_t pad_8A[0x2];
			int16_t centre_x;  /* x the seagull circles around, where its flight out ended */
			uint8_t pad_8E[0x2];
			int16_t centre_y;  /* y the seagull circles around, where its flight out ended */
			uint8_t pad_92[0x6];
			int16_t y_angle;   /* phase of the up and down swing, 4096 a turn, 64 more each frame */
		} title_seagull;
		/* a traffic car or figure on the road, run by traffic_car_update, traffic_stopping_car_update or
		   traffic_figure_update */
		struct
		{
			uint8_t pad_02[0x12];
			uint32_t leader;             /* unused by this name: the vehicle ahead, which followers and pulled
			                                vehicles keep under their own names */
			uint32_t record;             /* its traffic_record; a line's leader has its traffic_line_record here
			                                until its start function replaces it */
			int16_t position;            /* unused by this name: the same bytes as object.position */
			uint8_t pad_1E[0x2];
			int16_t x_offset;            /* unused by this name: the same bytes as object.x_offset */
			int16_t x_offset_sign;       /* upper half of x_offset written as 32 bits; nothing reads it */
			int16_t y_offset;            /* unused by this name: the same bytes as object.y_offset */
			int16_t y_offset_sign;       /* upper half of y_offset written as 32 bits; nothing reads it */
			uint16_t position_fraction;  /* unused by this name: the same bytes as object.position_fraction */
			uint8_t pad_2A[0x2];
			int16_t speed;               /* speed along the road, 128ths of a segment a frame; read by a crash into
			                                it */
			int16_t sideways_speed;      /* sideways speed read by a crash into it; no traffic function sets it, so
			                                it stays 0 */
			int16_t screen_x;            /* screen x it was last drawn at (object.x): a quarter of it turns the angle
			                                it is seen from */
			uint8_t pad_32[0xD];
			int8_t side;                 /* unused by this name: the same byte as object.side */
			uint8_t pad_40[0x20];
			uint32_t hit_box;            /* box it is hit with, from its sprite record; read by traffic_hit_check */
			uint8_t pad_64[0x6];
			uint16_t weight;             /* weight against the screen car's in a crash, from its sprite record */
			uint8_t pad_6C[0x14];
			uint8_t passed;              /* 0 until the screen's car goes past it, then non-zero; each change plays
			                                passing_sound (traffic_car_draw) */
			uint8_t passing_sound;       /* sound requested when the car passes it or it passes the car */
			uint8_t hit_sound;           /* its own sound when the car hits it, played a little later; 0 none */
			uint8_t pad_83[0x1];
			uint16_t stop_distance;      /* segments it still travels before it starts to stop (stopping cars and
			                                figures) */
			uint8_t stopping;            /* 1 once stop_distance has run out: speed then drops by 1 each segment down
			                                to 0 */
			uint8_t shake;               /* frames of the shake after a hit, 1-20; 0 not shaking */
		} traffic;
		/* a vehicle of a convoy behind its first (traffic_follower_update), started by traffic_car_start_convoy */
		struct
		{
			uint8_t pad_02[0x12];
			uint32_t leader;         /* the vehicle ahead of it in the line: it ends when that one has ended */
			uint32_t record;         /* its traffic_record, set by traffic_car_start_convoy and read as
			                            traffic.record */
			uint8_t pad_1C[0x44];
			uint32_t hit_box;        /* unused by this name: its hit box is set and read as traffic.hit_box */
			uint8_t pad_64[0x20];
			uint16_t stop_distance;  /* copied from the vehicle ahead; traffic_car_update does not count it, only the
			                            next vehicle started copies it */
		} traffic_follower;
		/* the delayed sound of a traffic object the car has hit (traffic_hit_sound_wait), started by
		   traffic_start_hit_sound */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t delay;  /* frames left until the sound plays, from 15 */
			uint8_t pad_11[0x1];
			uint8_t sound;  /* sound to request, the hit object's hit_sound */
		} traffic_hit_sound;
		/* the object that starts the traffic of the leader's stage as it comes into view (traffic_spawner_update) */
		struct
		{
			uint8_t pad_02[0x16];
			uint32_t list;           /* next entry to start in the stage's traffic list */
			int16_t stage_start;     /* segment added to the entries' positions: 0 at first, the leader's place when
			                            the stage changed */
			uint8_t stage;           /* stage whose list is in use, compared with the leader's stage */
			uint8_t pad_1F[0xD];
			uint16_t traffic_level;  /* 8 less the number of racers plus the game difficulty; entries with a higher
			                            level are left out */
		} traffic_spawner;
		/* the choice of transmission (transmission_choice_run), started by car_select_run: panels, their colours and
		   their slide */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t shown_transmission;  /* transmission whose panel colours were last queued (0 automatic, 1
			                                manual), 255 at first */
			uint8_t pad_0A[0x6];
			uint8_t manual_cycle;        /* frames counted on the MANUAL panel's colours; half of it indexes
			                                manual_panel_palette_lists, 0 again at its end */
			uint8_t pad_11[0x1];
			uint8_t automatic_cycle;     /* frames counted on the AUTOMATIC panel's colours; half of it indexes
			                                automatic_panel_palette_lists, 0 again at its end */
			uint8_t slide_frames;        /* frames left of the panels sliding aside, 10 */
			uint32_t car_select;         /* the car select object, read for transmission_chosen and the second tile
			                                layer's scroll */
			uint8_t pad_18[0x14];
			int16_t slide_step;          /* added each frame of the slide to x and the second layer's horizontal
			                                scroll: 16 after manual, -16 after automatic */
		} transmission_choice;
		/* the label on a transmission panel (transmission_label_follow), started by the panel */
		struct
		{
			uint8_t pad_02[0x12];
			uint32_t panel;    /* the panel it rides on, whose place and palette it takes; it ends with it */
			uint8_t pad_18[0x8];
			int16_t x_offset;  /* no use by this name: the C uses the object's x_offset, the label's x from the
			                      panel's */
			uint8_t pad_22[0x2];
			int16_t y_offset;  /* no use by this name: the C uses the object's y_offset, the label's y from the
			                      panel's */
		} transmission_label;
		/* any object turntable_draw places on the car select's turntable: the attendant, the cars, the scenery */
		struct
		{
			uint8_t pad_02[0x1A];
			uint16_t size;  /* sprite size that turntable_draw multiplies by the perspective scale */
		} turntable;
		/* one of the eight cars on the car select's turntable (turntable_car_show), started by car_select_run */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t car;          /* car model, 0-7, which is also its place round the turntable (car times 512) */
			uint8_t pad_0A[0xA];
			uint32_t car_select;  /* the car select object, read for the turntable's angle and car_chosen */
			uint8_t pad_18[0x4];
			uint16_t size;        /* sprite size for turntable_draw, 256 */
		} turntable_car;
		/* one of twelve groups of scenery round the car select's turntable (turntable_scenery_show), started by
		   car_select_run */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t group;               /* which entry of turntable_scenery_groups it shows, 0-11 */
			uint8_t pad_0A[0xA];
			uint32_t car_select;         /* the car select object, read for the turntable's angle */
			uint32_t item_list;          /* the group's items, closed by one of negative angle */
			uint16_t size;               /* sprite size for turntable_draw, the low 12 bits of the group's size */
			uint8_t pad_1E[0xE];
			uint16_t angle;              /* the turntable's angle, copied each frame and taken from each item's */
			uint8_t pad_2E[0x22];
			uint32_t previous_place;     /* no use by this name: the C uses the object's previous_place, taken from
			                                previous_places for each item drawn and saved back */
			uint8_t pad_54[0x2C];
			uint16_t item_places[0x40];  /* two 16-bit values per item: the C never uses the first; the second keeps
			                                its flags bit 5 (drawn the frame before), 0 if not drawn */
		} turntable_scenery;
		/* the waiting message of the car select (waiting_banner_show), started by car_select_run once the choices
		   are made */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t timer;        /* frames left of the message shown (20) or hidden (10) */
			uint8_t pad_11[0x3];
			uint32_t car_select;  /* the car select object, read for entry_over, which changes the message */
		} waiting_banner;
		/* a letter of WELCOME! on the car select (welcome_letter_show), the eight started by welcome_letter_start */
		struct
		{
			uint8_t pad_02[0x7];
			uint8_t index;          /* which letter, 0-7: its entry of welcome_letter_places */
			uint8_t pad_0A[0x6];
			int16_t delay;          /* frames before the letter appears, two more for each letter */
			uint16_t frames_left;   /* frames left until the letter ends, 45 from the start */
			uint8_t pad_14[0x4];
			uint32_t palette_list;  /* next palette in welcome_letter_palette_steps, moved on by step_palette */
		} welcome_letter;
		/* the WEST BOUND / EAST BOUND panel before the first fork (west_east_panel_update): rises from below the
		   screen, then goes down past segment 592 or out of time */
		struct
		{
			uint8_t pad_02[0xE];
			uint8_t colour_count;   /* counts up each frame the panel is drawn; every 4 it steps to the next of its 4
			                           palettes */
			uint8_t pad_11[0x6F];
			uint16_t base_palette;  /* first of the 4 palettes the panel cycles through */
		} west_east_panel;
	};
};

/* the screen's own car, kept between frames: timing, view, driving, the course built ahead and crash state; reached
   through player_car and cleared by clear_race_state. pad_: bytes of the screen's car that nothing in the C reads or
   writes by name; cleared with the whole structure */
struct car
{
	uint32_t object;               /* the screen's player_car object, set by player_car_update; read for its state,
	                                  flags and countdown */
	uint32_t race_time;            /* race time of the car in thousandths of a second: from the host record, and the
	                                  finish time at the goal */
	uint32_t checkpoint_time;      /* race time at the car's last checkpoint, in hundredths of a second; set and read
	                                  by lap_timer_update */
	uint8_t pad_0C[0x6];
	uint16_t time_left;            /* race time left as the screen shows it, in task frames; kept by
	                                  time_left_display_update */
	uint8_t song;                  /* radio song chosen, 0-9: first the model's own, then changed by car_radio_update */
	uint8_t pad_15[0xB];
	int32_t view_x;                /* world x of the eye of the shown view: player_car_place_view works it out,
	                                  player_car_publish swaps it */
	int32_t view_y;                /* world height of the eye of the shown view, handled as view_x */
	int32_t view_z;                /* world z of the eye of the shown view, handled as view_x */
	uint16_t view_pitch;           /* pitch of the shown view, 4096 a turn; tilts the traffic and picks the car's
	                                  animation row */
	uint16_t view_yaw;             /* yaw of the shown view, 4096 a turn; the backgrounds scroll by it */
	uint16_t road_pitch;           /* pitch toward the road ahead of the view, before its tilt;
	                                  race_background_update scrolls by its sine */
	uint16_t segment_fraction;     /* how far the car is into its segment, in course units (about 128 a segment) */
	uint32_t segment_progress;     /* segment_fraction in 256ths, kept between frames; player_car_drive adds the
	                                  forward speed to it */
	int16_t road_x;                /* car's place across the road, signed from the middle, at most half the road's
	                                  width plus 96 */
	uint16_t segment_remaining;    /* rest of the car's segment ahead of it, in course units; copied into the ring of
	                                  views */
	uint32_t window_record;        /* road segment at window_offset, set as the course is built; nothing in the C
	                                  reads it */
	uint16_t segment_offset;       /* the car's segment in the ring of road_segments, as index times 32 (128
	                                  segments) */
	uint16_t window_segment;       /* segment the drawn road starts at, behind the car; object positions are compared
	                                  with it */
	uint16_t segment;              /* the car's segment counted along the course from its start; course objects are
	                                  set off by it */
	uint16_t stage_segments;       /* number of the last segment built within its stage (-1 none yet); road objects
	                                  are placed by it */
	uint16_t stage_start;          /* built_segments where the stage being built begins */
	uint16_t reached_stage_start;  /* stage_start of the stage the car has reached; route_map_update measures the leg
	                                  from it */
	uint16_t surface_next_start;   /* segment where the next stage's roadside surfaces take over from the current
	                                  lists */
	uint16_t surface_start;        /* segment the current roadside surface lists count their ends from */
	uint32_t torque_curves;        /* torque points of the car's model and transmission, turned into the force table
	                                  of each gear */
	uint32_t gear_ratios;          /* ratio of each gear of the car's model and transmission */
	uint32_t handling;             /* handling record of the car's model, set by player_car_load_gears and read by
	                                  player_car_drive */
	uint8_t pad_5C[0x4];
	uint8_t model;                 /* the car's model, 0-7: picks its handling, sounds, animations and crash physics */
	uint8_t transmission;          /* transmission chosen: 0 automatic, 1 manual */
	uint8_t gear;                  /* gear engaged, 0 the lowest up to top_gear; changed by gear_indicator_update
	                                  with the shift buttons */
	uint8_t top_gear;              /* highest gear of the car's model and transmission */
	uint8_t gear_ratio;            /* ratio of the gear engaged: sets its top speed and the revs for a speed */
	uint8_t wheel_slip;            /* FF while the wheels spin or lock, 0 with grip */
	uint8_t moving;                /* FF while the car moves, 0 standing; nothing in the C reads it */
	uint8_t skidding;              /* FF while the cornering is past the model's grip and the car skids, 0 else */
	uint16_t catch_up_target;      /* catch-up bonus wanted, 0-31, from the segments to the car ahead */
	uint16_t catch_up;             /* catch-up bonus in force, one step a frame toward its target: adds speed, eases
	                                  the push out of turns */
	uint8_t pad_6C[0x4];
	uint16_t revs;                 /* engine revs, 0 to 65535: the rev meter, the shift checks and the engine sound
	                                  follow it */
	uint8_t pad_72[0x2];
	uint16_t speed;                /* car's speed, in 256ths of a course unit a frame */
	uint8_t pad_76[0x6];
	uint8_t off_road;              /* FF while a wheel is past the edge of the road, 0 on it */
	uint8_t pad_7D[0x1];
	uint16_t brake_lights;         /* 2 while braking, else 0: added to the palette of the car's body */
	uint32_t next_x;               /* x of the end of the course built so far, given to the segment being built */
	uint32_t next_y;               /* height of the end of the course built so far, given to the segment being built */
	uint32_t next_z;               /* z of the end of the course built so far, given to the segment being built */
	uint8_t pad_8C[0x4];
	uint32_t next_x_fine;          /* next_x in 256ths, moved along each new segment's heading and pitch */
	uint32_t next_y_fine;          /* next_y in 256ths, moved along each new segment's pitch */
	uint32_t next_z_fine;          /* next_z in 256ths, moved along each new segment's heading and pitch */
	uint8_t width_code;            /* width code of the course run being built, given to segments whose width holds */
	uint8_t width_changing;        /* FF while the road built is widening or narrowing (its segments get width code
	                                  0) */
	uint8_t pad_9E[0x2];
	uint32_t course_entry;         /* next course record to read; while waiting at a fork, the one holding its
	                                  branches */
	uint16_t window_offset;        /* place in the ring of the window's first segment, as index times 32 */
	uint16_t build_offset;         /* place in the ring where the next segment is written, as index times 32 */
	uint16_t build_end_offset;     /* ring place the course is built up to: 104 segments past the window's start */
	uint16_t built_segments;       /* segments of the course built since the race began */
	uint16_t prebuilt_segments;    /* segments built at the start, as far as the view reaches */
	uint16_t run_left;             /* segments still to build of the current course run */
	uint32_t pitch_angle;          /* pitch of the road being built, in 65536ths of an angle step (4096 a turn) */
	uint32_t heading_angle;        /* heading of the road being built, in 65536ths of an angle step (4096 a turn) */
	uint16_t pitch_step;           /* pitch change of each segment of the current run, in 256ths of an angle step */
	uint16_t heading_step;         /* heading change of each segment of the current run, in 256ths of an angle step */
	uint16_t road_width;           /* width of the road being built, in course units */
	int16_t road_width_step;       /* change of road_width each segment toward the target, 0 once there */
	uint16_t road_width_target;    /* width the current course run widens or narrows the road to */
	uint16_t course_records_read;  /* count of course records read; nothing in the C reads it */
	uint8_t pad_C4[0x5];
	uint8_t branch;                /* branch taken at the last fork, 0 left, 1 right: picks the road objects and
	                                  background that follow */
	uint8_t new_branch;            /* FF when a fork's branch is taken, until race_background_update clears it */
	uint8_t at_fork;               /* FF while the course building waits at a fork for the route to be decided */
	uint8_t forks_reached;         /* forks reached by the course being built */
	uint8_t extensions_shown;      /* forks decided already answered with the EXTEND TIME message */
	uint8_t road_event;            /* road event of the current course run, given to each segment built */
	uint8_t pad_CF[0x1];
	uint8_t forks_taken;           /* forks whose branch the car's course has taken */
	uint8_t stage_history[0x6];    /* stages of the car's route: the first, then one for each fork taken */
	uint8_t branch_history[0x5];   /* branch taken at each fork, in order: 0 left, 1 right */
	int32_t view_matrix_xx;        /* view rotation, 16384 is 1.0: world x into the view's across */
	int32_t view_matrix_xy;        /* view rotation: world height into the view's across, always 0 */
	int32_t view_matrix_xz;        /* view rotation: world z into the view's across */
	int32_t view_matrix_yx;        /* view rotation: world x into the view's up */
	int32_t view_matrix_yy;        /* view rotation: world height into the view's up */
	int32_t view_matrix_yz;        /* view rotation: world z into the view's up */
	int32_t view_matrix_zx;        /* view rotation: world x into the view's depth */
	int32_t view_matrix_zy;        /* view rotation: world height into the view's depth */
	int32_t view_matrix_zz;        /* view rotation: world z into the view's depth */
	uint16_t view_shift_nod;       /* view moved back (negative) or on along the road by the nod of speeding up and
	                                  braking */
	uint16_t view_pitch_nod;       /* view tilt of the same nod, in angle steps */
	uint16_t view_rise;            /* height added to the view's target while it lags rises and drops, -8 to 8 */
	uint16_t view_side;            /* view moved across the road, following the sideways slide of a skid */
	uint16_t view_shift_lift;      /* view moved along the road by the fork camera */
	uint16_t view_pitch_lift;      /* view tilt added by the fork camera before a fork */
	uint16_t view_shift_intro;     /* view moved back for the opening: starts at -1440 and race_opening_update brings
	                                  it to 0 */
	uint16_t view_pitch_intro;     /* view tilt for the opening: starts at 240 and race_opening_update eases it to 0 */
	uint16_t view_shift_rival;     /* view pulled back while a rival is close, 0 to -256 */
	uint16_t view_pitch_rival;     /* view tilt added while a rival is close, 8 a step */
	uint8_t pad_114[0xC];
	uint16_t hit_across;           /* half the distance across the road from the car's box to the item hit; nothing
	                                  in the C reads it */
	uint16_t hit_along;            /* half the distance along the road from the car's box to the item hit; nothing in
	                                  the C reads it */
	uint8_t pad_124[0x2];
	uint16_t bounce_damping;       /* 256ths of the bounce speed kept at each landing of a crash */
	uint16_t push_decay;           /* 256ths of the sideways push of a hit kept each frame */
	uint16_t gravity;              /* taken from the bounce speed each frame of a crash */
	uint16_t speed_change_decay;   /* 256ths of the speed change of a hit kept each frame */
	uint8_t pad_12E[0x2];
	uint32_t crash_table;          /* crash entries of the car's model, one picked by the strength of each hit */
	uint8_t crash_sound;           /* sound of the hit's crash, played after its delay (0 none, and then another text
	                                  is shown) */
	uint8_t crash_sound_delay;     /* frames left until the crash sound, 10 at the hit */
	uint8_t crash_text;            /* FF on a hit until race_car_draw starts the text over the car */
	uint8_t crash_body_shown;      /* FF while the car is drawn with a body without wheels; fork_camera_update holds
	                                  meanwhile */
	uint8_t pad_138[0x8];
	uint8_t wheel_effect_sides;    /* sides whose wheels raise a spray: bit 0 that of wheel_effect_1, bit 1 of
	                                  wheel_effect_2 */
	uint8_t wheel_effect_1;        /* spray of one side's wheels: 1 wheelspin, 2 braking, 3 skid, 11 shift, or the
	                                  roadside's */
	uint8_t wheel_effect_2;        /* spray of the other side's wheels, values as wheel_effect_1 */
	uint8_t pad_143[0x1];
	uint8_t shift_spin;            /* frames left of wheelspin after a shift at high revs, counted down by
	                                  gear_indicator_update */
	uint8_t hard_acceleration;     /* FF when the speed rose by more than 160 in a frame without wheelspin, 0 else */
	uint8_t surface_stage;         /* stage whose roadside surfaces were last taken; nothing in the C reads it */
	uint8_t slowed_frames;         /* frames left of the slowing after hitting a fork sign, 15 at the hit */
	uint32_t surface_entry_1;      /* current entry of the first roadside surface list of the stage */
	uint32_t surface_entry_2;      /* current entry of the second roadside surface list of the stage */
	uint8_t pad_150[0x30];
	uint8_t time_up;               /* FF once the race time shown reaches 0, set by time_left_display_update and read
	                                  by player_car_update */
	uint8_t at_goal;               /* FF once the car has reached the goal line, set by goal_update */
	uint8_t race_over;             /* FF once the time was up and the car's run is over, set by player_car_update */
	uint8_t pad_183[0x17D];
};

/* how far a screen has followed the race: checkpoint passes taken from the host's record, their order and times, the
   route and the leader; race_progress_update fills it, clear_race_state clears it. pad_: bytes of the structure
   nothing in the C reads or writes by name; cleared with the rest */
struct race_progress
{
	uint8_t counted_stages[0x8];                /* the stage_count of each player when last counted; only the host's
	                                               screen keeps it, to notice a new checkpoint pass */
	uint8_t counted_passes[0x6];                /* cars the host has counted past each checkpoint (0-4 the forks, 5
	                                               the goal): gives the next car its pass_order */
	uint8_t pad_0E[0x4];
	uint8_t pass_seen;                          /* the host record's checkpoint passes already taken here, compared
	                                               with its pass_count */
	uint8_t pad_13[0x1];
	uint8_t route_stages[0x5];                  /* the stage each fork led the first car to; read by the route map to
	                                               place its legs */
	uint8_t forks_decided;                      /* forks whose way the first car has set; the course is built past a
	                                               fork and the extend time shown when it rises */
	uint8_t route_branches[0x6];                /* the side the first car took at each fork (0 left, 1 right); read
	                                               by the course and the route map */
	uint16_t leader_window_segment;             /* the leader's window_segment; traffic_spawner_update starts a new
	                                               stage's traffic from it */
	uint8_t leader_stage;                       /* the stage the leader is in; traffic_spawner_update takes that
	                                               stage's traffic list */
	uint8_t pad_23[0x7];
	uint8_t checkpoint_passes[0x6];             /* cars that have passed each checkpoint: the rows of the checkpoint
	                                               board */
	uint8_t checkpoint_orders[0x30];            /* each car's place at each checkpoint (0 first), by checkpoint (8
	                                               each), then player; read by stage_result_line_draw */
	uint8_t checkpoint_order[0x30];             /* the players in the order they passed each checkpoint, by
	                                               checkpoint (8 each), then place; read by the checkpoint board */
	uint16_t checkpoint_times_by_player[0x30];  /* race time at each checkpoint in hundredths of a second plus the
	                                               order, by checkpoint (8 each), then player; checkpoint 5 is the
	                                               finish */
	uint16_t checkpoint_times[0x30];            /* the same times by checkpoint (8 each), then the order the cars
	                                               passed it in; nothing in the C reads them */
	uint8_t checkpoints_passed[0x8];            /* checkpoints each player has passed; the lap timer and the
	                                               checkpoint board watch the screen's own player's */
	uint8_t pad_158[0x8];
};

/* the box a car takes on the road this frame, built by player_car_build_hit_boxes into screen car_hit_boxes and
   player_car_hit_box and tested by hits.c */
struct car_hit_box
{
	uint16_t player;         /* the car's player, 0-7 */
	uint32_t racer_record;   /* the car's race record (the copy every screen reads); its car_flags tell whether it
	                            can be hit */
	uint16_t first_segment;  /* segment the car is at */
	uint16_t last_segment;   /* first_segment plus 4: items and cars from there on are not reached */
	uint16_t along_start;    /* start of the box along the road, in 128ths of a segment from first_segment */
	uint16_t along_end;      /* end of the box along the road, in 128ths of a segment from first_segment */
	uint16_t across_start;   /* the box's side toward negative road_x */
	uint16_t across_end;     /* the box's side toward positive road_x */
};

/* the camera of one frame of a screen's race: where it is, its angles and the road's window; player_car_publish
   keeps the last eight in screen views and draws from shown_view. pad_: bytes of the view nothing in the C reads or
   writes by name; cleared with the views */
struct view
{
	uint32_t x;                  /* the view's place in the world, x */
	uint32_t y;                  /* the view's place in the world, y */
	uint32_t z;                  /* the view's place in the world, z */
	uint16_t pitch;              /* up and down angle of the view, 4096 a turn */
	uint16_t yaw;                /* sideways angle of the view, 4096 a turn */
	uint16_t window_offset;      /* place in road_segments where the view's window of road starts, in steps of 32 a
	                                segment */
	uint16_t horizon_line;       /* the horizon's line on the screen for this view */
	uint16_t segment_remaining;  /* the car's segment_remaining of that frame; nothing in the C reads it back */
	uint8_t pad_16[0xA];
};

/* one segment of the road built ahead of the car, in the screen's ring of 128 (road_segments); written by
   player_car_build_segment. pad_: bytes of the segment nothing in the C reads or writes by name;
   player_car_start_course clears the first quarter of the ring */
struct road_segment
{
	uint16_t heading;     /* the road's heading at the segment, 4096 a turn */
	uint16_t pitch;       /* the road's pitch at the segment, 4096 a turn */
	uint32_t x;           /* where the segment is in the world, x */
	uint32_t z;           /* where the segment is in the world, z */
	uint32_t y;           /* height of the road at the segment */
	uint16_t width;       /* the road's width; player_car_project_road scales it for the view */
	uint16_t half_width;  /* half the width: the road's edges, from which objects and hits are placed across the road */
	uint8_t width_code;   /* the course run's width code, 0 while the width is changing; copied to the projected
	                         segment */
	uint8_t road_event;   /* the course run's event number, copied to the projected segment, where the road's drawing
	                         acts on it */
	uint8_t pad_16[0xA];
};

/* a segment of the road ahead as the screen shows it, one for each segment in view from the window on; written by
   player_car_project_road. pad_: bytes nothing in the C reads or writes */
struct projected_segment
{
	uint16_t scale;        /* size of things at its distance, which offsets and sizes are multiplied by; 0 not shown */
	uint16_t width;        /* road's width on the screen, read by road_surface_lines */
	uint16_t x;            /* screen x of the road's centre */
	uint16_t y;            /* screen y of the road's surface */
	uint16_t depth_layer;  /* sprite list layer for what stands at this distance, from depth_layers_by_depth */
	uint8_t pad_0A[0x2];
	uint8_t width_code;    /* width code of the road's segment, which road_surface_lines takes as its page set */
	uint8_t road_event;    /* road event of the road's segment, read by road_surface_lines */
	uint8_t pad_0E[0x2];
};

/* what an object or a road row's item was drawn with, kept for one frame: the halfway copy of its sprites averages
   both frames; a ring in the screen's sprite_places */
struct sprite_place
{
	uint16_t height;      /* height zoom (smoothed objects) or height drawn (road rows) last frame */
	uint16_t width;       /* width zoom (smoothed objects) or width drawn (road rows) last frame */
	uint16_t y;           /* screen y it was drawn at; road_row_draw gives a skipped item a place off the screen */
	uint16_t x;           /* screen x it was drawn at; road_row_draw gives a skipped item a place off the screen */
	uint16_t rom_offset;  /* road rows: the image drawn; the halfway copy is averaged only when this frame's is the
	                         same */
	uint16_t mirror_x;    /* road_row_pair_draw: screen x of the item's mirrored sprite */
	uint32_t spare;       /* written only when the place after a row's last item is cleared; nothing reads it */
};

/* one layer of the sprite list: the groups of sprites queued in it this frame; finish_sprite_list chains the layers
   in order and empties them */
struct depth_list
{
	uint16_t head;  /* jump to the layer's newest group, which leads on to the older ones; 0 the layer is empty */
	uint16_t tail;  /* jump entry after the layer's first group, pointed at the next layer by finish_sprite_list; a
	                   pointer in the C's host part */
};

/* the race's part of a race record, cleared by race_record_clear: the published car, checkpoint passes and times; at
   the network check the master's course records travel in it. pad_: bytes after the race time that nothing in the C
   reads or writes by name; cleared with the race's part */
struct race_state
{
	int32_t world_x;                /* car's world x, published each frame and used to draw it */
	int32_t world_y;                /* car's world height: the road's plus its bounce */
	int32_t world_z;                /* car's world z, published each frame and used to draw it */
	uint16_t animation;             /* sprite animation of the car's body */
	uint16_t palette;               /* palette of the car's body */
	uint16_t segment_fraction;      /* how far the car is into its segment, in course units */
	uint16_t segment;               /* the car's segment counted along the course from its start */
	int16_t road_x;                 /* car's place across the road, signed from the middle */
	uint16_t window_segment;        /* segment the car's drawn road starts at, behind the car */
	uint16_t car_choice_and_model;  /* low byte the car chosen (model + 1, 0 none), high byte the car's model, 0-7 */
	uint8_t frame;                  /* frame of the body's animation */
	uint8_t view_slot;              /* slot of the ring of views written with this record, so the view drawn is of
	                                   the same frame */
	uint16_t speed;                 /* car's speed, as car.speed */
	int16_t sideways_speed;         /* car's speed across the road, signed; used in car-to-car hits */
	uint8_t wheel_effect_sides;     /* sides whose wheels raise a spray, bits as car.wheel_effect_sides */
	uint8_t wheel_effect_1;         /* spray of one side's wheels, as car.wheel_effect_1 */
	uint8_t wheel_effect_2;         /* spray of the other side's wheels, as car.wheel_effect_2 */
	uint8_t hard_acceleration;      /* FF at hard acceleration: race_car_draw shows the acceleration smoke */
	uint16_t segment_pitch;         /* pitch of the road segment under the car, 4096 a turn */
	int16_t bounce_height;          /* car's height above the road in a crash bounce */
	uint16_t car_flags;             /* flags of the car's object; bit 3 set (immune after a hit) spares it car-to-car
	                                   hits */
	uint8_t link_pad_5A;            /* sent over the link with the record; the game logic neither sets nor uses it */
	uint8_t link_pad_5B;            /* sent over the link with the record; the game logic neither sets nor uses it */
	uint8_t ready;                  /* FF once the player has finished its selections; players_not_ready waits for
	                                   all */
	uint8_t started;                /* FF once the countdown is over (not in the demo); only the link sends it on */
	uint8_t finished;               /* FF once the car's finish time is recorded */
	uint8_t published;              /* FF while the record holds a published car, 0 after clear_published_car */
	uint8_t stage_count;            /* forks the course built for the car has reached, plus 1 at the goal; each rise
	                                   is a checkpoint pass */
	uint8_t pass_seen;              /* pass_count of the host record this player has already taken */
	uint8_t stage;                  /* stage of the course being built for the car; with the branch it gives the
	                                   stage after a fork */
	uint8_t pass_count;             /* checkpoint passes announced by the host record */
	uint8_t pass_player;            /* player of the last checkpoint pass announced */
	uint8_t pass_checkpoint;        /* checkpoint of that pass, 0-4 the forks, 5 the goal */
	uint8_t pass_order;             /* how many cars had passed that checkpoint before: 0 the first */
	uint8_t pass_branch;            /* branch of that pass, 0 left, 1 right, from the side of the road the car was on */
	uint16_t pass_time;             /* race time of that pass in hundredths of a second, plus its order */
	uint16_t time_left;             /* race time left in task frames, counted down in the host record */
	uint32_t race_time;             /* race time in thousandths of a second, counted up in the host record */
	uint8_t pad_40[0x10];
};

/* one seat's controls for a frame: the game keeps one for each seat (pack_seat_inputs) and link race records carry
   one; queue_screen_inputs reads it */
struct seat_inputs
{
	uint8_t buttons;  /* bit 6 START, bits 4-5 the gear shift up and down, bits 0-3 the other buttons; 1 pressed */
	uint8_t wheel;    /* the steering wheel, 0-255: the calibrated analog reading inverted */
	uint8_t gas;      /* the accelerator pedal, 0-255, calibrated */
	uint8_t brake;    /* the brake pedal, 0-255, calibrated */
};

/* a player's race record: races holds this machine's two, race_copies the eight every screen reads, brought in from
   the link */
struct race
{
	uint8_t machine;                         /* this machine's number on the link, 1-4 (1 is the master) */
	uint8_t player;                          /* player number of the record, 0-7 */
	uint8_t car_number;                      /* car number of the seat: from the cabinet ID, 0 and 1 alone; picks the
	                                            number tag over a rival */
	uint8_t master_advertise_sound;          /* the master cabinet's advertise sound setting, taken by the others */
	uint8_t master_steering_wheel_reaction;  /* the master cabinet's steering wheel reaction setting */
	uint8_t master_coins_per_credit;         /* the master cabinet's coins per credit setting */
	uint8_t master_first_chute_multiplier;   /* the master cabinet's first coin chute multiplier */
	uint8_t master_bonus_adder;              /* the master cabinet's bonus adder setting */
	uint8_t master_coin_setting;             /* the master cabinet's coin setting */
	uint8_t master_free_play;                /* the master cabinet's free play setting */
	uint8_t master_game_difficulty;          /* the master cabinet's game difficulty */
	int8_t master_time_difficulty[0x6];      /* the master cabinet's time difficulty, one value a checkpoint, added
	                                            to the time given there */
	uint8_t record_serial;                   /* counts the course records this player entered; a change makes
	                                            course_records_update take it */
	uint8_t record_model;                    /* car model of the record entered */
	uint8_t record_name;                     /* first letter of the name of the record entered */
	uint16_t record_name_rest;               /* the other two letters of that name, the second in the low byte */
	uint16_t finish_time;                    /* the player's time at the goal, in hundredths of a second */
	uint8_t record_course;                   /* which course record the entry is for: the goal stage less 21 */
	uint8_t entry_request;                   /* FF while the player has pressed START to join and is not yet taken in */
	uint16_t entry_frames;                   /* task frames left to join the race, counted down in player 0's record */
	uint8_t entry_serial_seen;               /* last entry_serial of player 0's record this one has acted on */
	uint8_t entry_serial;                    /* raised by player 0's record each time it takes a player in or closes
	                                            the entries */
	uint8_t entrant;                         /* player taken in by the last entry_serial, FF when the entries closed */
	uint8_t racer_count;                     /* players in the race */
	uint8_t race_order[0x8];                 /* players of the race by number: the host record keeps them sorted, the
	                                            leader first */
	uint8_t game_over;                       /* FF once this player's game is over; race_entries_update reads all of
	                                            them */
	uint8_t players_this_side;               /* players on this side of an ISDN connection, brought by the link */
	uint8_t players_other_side;              /* players on the other side of an ISDN connection, brought by the link */
	uint8_t link_status;                     /* ISDN line status brought by the link: bit 0 connected, bits 2-3
	                                            connecting */
	struct seat_inputs link_inputs;          /* buttons, wheel, gas and brake the link gives for the seat, used as
	                                            its controls on ISDN */
	struct race_state state;                 /* the race's part of the record: car, checkpoint passes and times */
};

/* a screen's video mixer settings as the game keeps them: vblank_update_mixer sends them to the mixer; each screen
   has a current set and a default set */
struct mixer_register_set
{
	uint16_t registers[0x1F];       /* the mixer's main settings, the tile layers' priorities among them */
	uint16_t colour_offset_select;  /* which of the two colour offsets each layer takes; step_screen_fade sets its
	                                   two top bits while a fade runs */
	uint16_t colour_offsets[0x6];   /* two colour offsets, red, green and blue each; step_screen_fade writes the
	                                   fade's level into the first */
	uint16_t last_registers[0x2];   /* the mixer's last two settings, sent together with the main ones */
};

/* a tile page waiting to be unpacked, an entry of the screen's ring unpack_queue of 64, taken by unpack_queued_step */
struct unpack_request
{
	uint32_t packed_data;  /* the packed data, in unpack's format */
	uint32_t destination;  /* place in the tile page memory where it is unpacked */
};

/* an entry of a screen's queue of colour uploads, filled by queue_palette_upload and copied to the palette by
   upload_queued_palettes */
struct palette_upload
{
	uint32_t colour_record;  /* the queued palette_block, or palette_block_list when the entry's list flag is set */
};

/* one of the cabinet's two screens and its player: its game mode, inputs, race, drawing lists, sound and LCD; its
   task and the vertical blank reach it through the pointer screen. pad_: bytes between the members that nothing
   reads or writes by these names; the ones after name_entries_seen are reached through it */
struct screen
{
	uint8_t index;                                      /* which of the two screens: 0 screen 1, 1 screen 2 */
	uint8_t player;                                     /* the player of this screen, 0-7 among all the linked
	                                                       cabinets */
	uint8_t car_number;                                 /* number of this seat's car: cabinet_id * 2 and + 1 when
	                                                       linked, 0 and 1 alone; picks its DJ message and pictures */
	uint8_t pad_03[0x1];
	uint32_t palette_ram;                               /* where this screen's palette memory is, set by init_screen;
	                                                       nothing in the C reads it back */
	uint32_t mixer;                                     /* where this screen's mixer settings are; the vertical blank
	                                                       and init_mixer write to it */
	uint32_t io_chip;                                   /* where this seat's input and output chip is, set by
	                                                       init_screen; nothing in the C reads it back */
	uint16_t eye_distance;                              /* how far the view sits behind the point it looks at; also
	                                                       used to work out the horizon's line */
	uint16_t draw_distance;                             /* how far ahead the road and objects are drawn, 128 a
	                                                       segment; player_car_update picks it by the number of
	                                                       racers */
	uint16_t sprite_origin_x;                           /* subtracted from an object's x to give its sprite's x */
	uint16_t sprite_origin_y;                           /* subtracted from an object's y to give its sprite's y */
	uint16_t view_pitch_base;                           /* resting pitch of the view, 4096 a turn, set by the car's
	                                                       model; nods, pulls and the fork camera add to it */
	uint16_t sprite_screen_bit;                         /* the bit every sprite of this screen carries in its width
	                                                       word, which says the screen that shows it */
	uint8_t pad_1C[0x4];
	uint32_t race_copy;                                 /* this player's record among race_copies, the copies both
	                                                       screens read */
	uint32_t race;                                      /* this player's own race record (races), the one the screen
	                                                       writes */
	uint8_t pad_28[0x18];
	uint8_t link_event;                                 /* message sent to the other side on ISDN in place of the
	                                                       seat's inputs: 0 none, 1 game started, 3 car presentation
	                                                       over, 5 title shown */
	uint8_t link_event_data_1;                          /* first byte sent after link_event: the attract car with
	                                                       event 5; cleared once sent */
	uint8_t link_event_data_2;                          /* second byte sent after link_event; only ever cleared, so
	                                                       it goes as 0 */
	uint8_t link_event_data_3;                          /* third byte sent after link_event; only ever cleared, so it
	                                                       goes as 0 */
	uint8_t link_event_data_4;                          /* fourth byte sent after link_event; only ever cleared, so
	                                                       it goes as 0 */
	uint8_t link_status;                                /* state of the ISDN line, from the race record: bit 0
	                                                       connected, bits 2-3 connecting */
	uint8_t link_status_set;                            /* bits of link_status that came on this frame; nothing in
	                                                       the C reads it */
	uint8_t link_status_cleared;                        /* bits of link_status that went off this frame; nothing in
	                                                       the C reads it */
	uint8_t link_status_changed;                        /* bits of link_status that changed this frame; nothing in
	                                                       the C reads it */
	uint8_t pad_49[0x17];
	uint32_t leader_record;                             /* race record of the player in the lead;
	                                                       traffic_spawner_update holds back traffic beyond its sight */
	uint32_t last_record;                               /* race record of the player in last place; nothing in the C
	                                                       reads it */
	uint32_t ahead_record;                              /* race record of the car one place ahead (itself when
	                                                       first): the catch-up and rival checks read it */
	uint32_t behind_record;                             /* race record of the car one place behind (itself when
	                                                       last), read when places change and by the rival checks */
	uint8_t leader_player;                              /* player in the lead, set by player_car_check_place;
	                                                       compared with the screen's own for the stage end sounds */
	uint8_t last_player;                                /* player in last place; nothing in the C reads it */
	uint8_t ahead_player;                               /* player one place ahead; nothing in the C reads it */
	uint8_t behind_player;                              /* player one place behind; nothing in the C reads it */
	uint8_t pad_74[0xC];
	uint8_t game_mode;                                  /* 0 power on, 1 restart, 2 title, 3 car presentation, 4 demo
	                                                       race, 5 ranking, 6 game, 7 entry invitation, 8 ISDN
	                                                       connection */
	uint8_t mode_step;                                  /* step within the game mode, each mode's own; 0 when a mode
	                                                       starts */
	uint8_t game_step;                                  /* step within a game, the demo race's race and the entry
	                                                       invitation; 0 when a mode starts */
	uint8_t game_mode_spare;                            /* cleared whenever game_mode changes, along with the steps;
	                                                       nothing in the C reads it */
	uint8_t pad_84[0x4];
	uint16_t mode_timer;                                /* task frames (30 a second) the game mode counts for its
	                                                       waits; the ISDN screen and the demo's fade in use only its
	                                                       low byte */
	uint8_t pad_8A[0x6];
	uint32_t demo_flags;                                /* bit 8 set during the attract demo race: the car drives
	                                                       itself and only some sounds play */
	uint32_t flags;                                     /* bit 0 a fade is running, 1 the goal ending is over, 2 send
	                                                       mixer_values, 3 send mixer_defaults (never set), 4 the
	                                                       player's car starts its ending */
	uint32_t game_start_time;                           /* the cabinet's total time in seconds when the game started,
	                                                       to work out how long it lasted */
	uint8_t attract_car;                                /* car (0-7) the attract mode is presenting and then
	                                                       demonstrates; taken from next_attract_car by the title
	                                                       screen */
	uint8_t record_course;                              /* course (0-9) whose records are shown: the one just
	                                                       finished, then the ranking steps through them */
	uint8_t next_attract_car;                           /* car the next title screen takes for attract_car, then
	                                                       moves on by one of 8 */
	uint8_t pad_9F[0x1];
	uint8_t first_stage;                                /* stage the race starts on (0 in a game, the demo's in the
	                                                       attract mode): its course, background and road pages */
	uint8_t route_stage;                                /* stage the route leads to, set as soon as a fork is
	                                                       decided; scenery streams and the car radio follow it */
	uint8_t built_stage_level;                          /* level of the stage whose segments are being built */
	uint8_t built_stage;                                /* stage whose segments are being built ahead of the car: its
	                                                       scenery, traffic, surfaces and background */
	uint8_t current_stage_level;                        /* level of the stage the car has entered (forks behind it):
	                                                       picks radio messages and the histogram entry */
	uint8_t route_stage_level;                          /* level of the stage ahead, one up at each fork taken; shown
	                                                       by the stage indicator */
	uint8_t current_stage;                              /* stage the car has entered, taken from built_stage; the
	                                                       route map measures the leg with it */
	uint8_t skip_scroll_update;                         /* nonzero makes the next vertical blank leave the tilemap
	                                                       scrolls alone; set by the route map */
	uint8_t pad_A8[0x8];
	uint16_t sprite_groups;                             /* sprite groups linked into depth_layers this frame; with 0
	                                                       the screen's list is ended without sprites */
	uint8_t pad_B2[0x2];
	uint32_t next_sprite_place;                         /* where in sprite_places the next sprite's place is kept */
	uint16_t horizon_line;                              /* the horizon's line on the screen, from the view's tilt;
	                                                       scrolls the race background */
	uint8_t pad_BA[0x6];
	uint32_t sprite_list_last;                          /* last entry written in the screen's sprite list; new
	                                                       sprites go after it */
	uint32_t sprite_list_limit;                         /* end of the sprite list being built: nothing is added at or
	                                                       past it */
	uint8_t pad_C8[0x8];
	uint32_t shown_view;                                /* the entry of views this frame is drawn from */
	uint8_t view_ring_slot;                             /* entry of views (0-7) written this frame */
	uint8_t pad_D5[0xC];
	uint8_t start_lamp_blink;                           /* frame count while a game can be started: bit 3 lights the
	                                                       START lamp */
	uint8_t entry_countdown_shown;                      /* nonzero while the entry countdown runs on this seat: its
	                                                       music then carries on into the car select */
	uint8_t pad_E3[0x1D];
	uint8_t wheel;                                      /* the steering wheel, 0-255 with 128 centred, as last queued
	                                                       from the seat */
	uint8_t gas;                                        /* the gas pedal, 0 released to 255, as last queued from the
	                                                       seat */
	uint8_t brake;                                      /* the brake pedal, 0 released to 255, as last queued from
	                                                       the seat */
	uint8_t controls_spare;                             /* written with the pedals and always 0; nothing in the C
	                                                       reads it */
	uint8_t pad_104[0x4];
	uint8_t input_write_place;                          /* entry of input_ring (0-7) the vertical blank writes next */
	uint8_t input_read_place;                           /* entry of input_ring (0-7) the screen's task reads next */
	uint8_t pad_10A[0x6];
	uint32_t buttons;                                   /* buttons held this frame: bits 0-3 others, 4-5 shift up and
	                                                       down, 6 START, 8-15 the input chip's second port */
	uint32_t previous_buttons;                          /* buttons held the frame before; nothing in the C reads it */
	uint32_t buttons_pressed;                           /* buttons that went down this frame, bits as buttons */
	uint32_t buttons_released;                          /* buttons that went up this frame, bits as buttons; nothing
	                                                       in the C reads it */
	uint8_t pad_120[0x10];
	uint32_t input_ring[0x8];                           /* eight frames of buttons queued by the vertical blank for
	                                                       the screen's task, which takes one a frame */
	uint8_t fade_level;                                 /* brightness the screen's fade is at, a 6-bit signed colour
	                                                       offset: -32 black, 0 normal, 31 white */
	int8_t fade_step;                                   /* added to fade_level at each step of the fade */
	uint8_t fade_end;                                   /* level at which the fade is over and flags bit 0 is cleared */
	uint8_t fade_kind;                                  /* fade to start: 0 to black, 1 from black, 2 to white, 3
	                                                       from white, 4 to red tint, 5 from red tint; 6 under way */
	uint8_t fade_channels;                              /* top three bits: which of red, green and blue the fade
	                                                       moves */
	uint8_t pad_155[0xB];
	struct mixer_register_set mixer_values;             /* the screen's copy of the mixer's settings, colour offsets
	                                                       included, which the vertical blank sends to the mixer */
	struct mixer_register_set mixer_defaults;           /* the mixer settings set at start, copied back over
	                                                       mixer_values when flags bit 3 asks */
	uint16_t road_top_line;                             /* highest screen line the drawn road reaches; limits the
	                                                       background's scroll and shifts the near backdrops */
	uint8_t background_changing;                        /* nonzero while the race background changes to another: its
	                                                       animations stop and the backdrops pan faster */
	uint8_t stage_background_change;                    /* nonzero when a road event asks for the stage's special
	                                                       background, not the one of the fork taken */
	uint8_t stage_background_branch;                    /* which of the two road events asked for it (0 or 1): picks
	                                                       the pages of the new background */
	uint8_t backdrops_leaving;                          /* nonzero tells the backdrops of the old background to end
	                                                       once off the screen */
	uint8_t background_fading;                          /* nonzero while the background's palettes are fading;
	                                                       palette cycles and the sunset fade wait for 0 */
	uint8_t background_at_start;                        /* nonzero until the first background change: new backdrops
	                                                       draw at once, without waiting to be off the screen */
	uint32_t road_palette_fades;                        /* the palette fade list of the road being driven;
	                                                       road_surface_update starts it and fades back along it */
	uint16_t background_scroll_y;                       /* the race background's vertical scroll this frame; the
	                                                       backdrops take their y from it */
	uint8_t pad_20E[0xF2];
	uint8_t accepted_players[0x8];                      /* per player, nonzero once its entry to the race is
	                                                       accepted; kept on player 0's screen only */
	uint32_t host_record;                               /* race record of the host, which decides places, passes and
	                                                       time; the demo points it at demo_record */
	uint8_t host_player;                                /* the first player entered in the race, its host */
	uint8_t pad_30D[0x2];
	uint8_t entrant_count;                              /* players entered in the race so far */
	uint8_t entrants[0x8];                              /* the players entered in the race, in order of entry; become
	                                                       the host record's race_order */
	uint8_t is_host;                                    /* nonzero when this screen's player is the host: it runs the
	                                                       race's progress and clock */
	uint8_t entry_accepted;                             /* nonzero once this screen's player is accepted into the
	                                                       race */
	uint8_t in_game;                                    /* nonzero from the car select to the end of the game;
	                                                       race_progress_update runs only then */
	uint8_t race_running;                               /* set while the race is being played and cleared at its end;
	                                                       nothing in the C reads it */
	uint8_t race_started;                               /* nonzero once the start countdown is over: the race clock
	                                                       runs and the order is sorted */
	uint8_t pad_31D[0x2];
	uint8_t place;                                      /* this screen's player's place in the race, 0 first */
	uint8_t places[0x8];                                /* each player's place in the race, 0 first, by player; also
	                                                       gives the grid order and the default car of the next game */
	uint8_t name_entries_seen;                          /* record_serial of each player already taken by
	                                                       course_records_update, one byte a player from here on */
	uint8_t pad_329[0x7];
	struct race_progress progress;                      /* how far this screen has followed the race */
	union
	{
		struct race demo_record;  /* the screen's own race record in the attract demo, standing in as the host's */
		struct
		{
			uint8_t pad_490[0x70];
			uint32_t own_hit_box;  /* the hit box of this screen's own car among car_hit_boxes; shares its bytes with
			                          demo_record */
		};
	};
	uint32_t hit_box_count;                             /* cars in car_hit_boxes this frame */
	struct car_hit_box car_hit_boxes[0x8];              /* hit boxes of the racers' cars, built each frame and
	                                                       checked against this screen's own */
	uint8_t pad_5A4[0xA];
	struct car_hit_box player_car_hit_box;              /* hit box built from this screen's own car state each frame;
	                                                       nothing in the C reads it */
	uint8_t pad_5C0[0x40];
	struct view views[0x8];                             /* ring of the views of the last eight frames, so that both
	                                                       screens draw the same frame */
	uint16_t stage_lengths[0x1F];                       /* length in segments of each of the 31 stages' courses,
	                                                       added up by init_screen */
	uint16_t branch_road_length;                        /* segments of the road past a stage's course, added to
	                                                       stage_lengths for the whole stage */
	uint8_t pad_740[0xC0];
	uint8_t sound_queue_read;                           /* next request of sound_queue to send (0-31); one goes each
	                                                       vertical blank */
	uint8_t sound_queue_write;                          /* next free entry of sound_queue (0-31), moved by
	                                                       queue_sound */
	uint8_t sound_queue[0x20];                          /* ring of 32 sounds requested for this screen, sent to the
	                                                       sound program one each vertical blank */
	uint8_t sound_start_cleared;                        /* cleared by start_sound_program; nothing in the C reads it */
	uint8_t pad_823[0x1D];
	uint8_t second_sound_queue_read;                    /* next request of second_sound_queue to send (0-31) */
	uint8_t second_sound_queue_write;                   /* next free entry of second_sound_queue (0-31) */
	uint8_t second_sound_queue[0x20];                   /* second ring of 32 sound requests; only the unused
	                                                       request_second_sound fills it */
	uint8_t pad_862[0x9E];
	uint32_t palette_upload_count;                      /* palette uploads waiting for the vertical blank */
	struct palette_upload palette_uploads[0x7F];        /* palettes queued to be copied to the screen's palette
	                                                       memory in the vertical blank */
	uint16_t unpack_state;                              /* low byte nonzero while tile pages wait to be unpacked;
	                                                       high byte: 0 take the next request, 1 reading it, FF
	                                                       copying a repeat */
	uint8_t unpack_read_place;                          /* entry of unpack_queue (0-63) to unpack next */
	uint8_t unpack_write_place;                         /* next free entry of unpack_queue (0-63) */
	uint32_t unpack_source;                             /* next packed byte of the request being unpacked */
	uint32_t unpack_destination;                        /* place in tile memory the next unpacked byte goes to */
	uint32_t unpack_copy_source;                        /* place in tile memory the repeat being copied reads from */
	uint8_t unpack_copy_count;                          /* bytes left of the repeat being copied */
	uint8_t unpack_flags;                               /* flag bits of the packed data not yet used, the next one in
	                                                       the top bit */
	uint8_t unpack_flags_left;                          /* counts down the flag bits of unpack_flags; at 0 the next
	                                                       flag byte is read */
	uint8_t pad_B13[0xED];
	struct unpack_request unpack_queue[0x40];           /* ring of 64 tile pages or blocks waiting to be unpacked
	                                                       while the screen waits for its frame */
	uint8_t pad_E00[0x100];
	uint32_t random_state;                              /* state of this screen's random_number */
	int32_t turntable_depth_offset;                     /* depth added to the car select's turntable scene: starts at
	                                                       -768 and rises to 0, so the scene shrinks into place */
	int32_t turntable_radius_offset;                    /* added to the radius of the turntable's ring of cars; the
	                                                       car select only sets it to 0 */
	uint8_t pad_F0C[0x2];
	uint8_t palette_fades_started;                      /* palette fades started, counted to spread the first steps
	                                                       of new fades over different frames */
	uint8_t nearing_fork;                               /* set when the fork camera has risen before a fork, for the
	                                                       radio's checkpoint message; cleared when route_stage
	                                                       changes */
	uint8_t lcd_text[0x10];                             /* the 16 characters of this screen's line of the cabinet's
	                                                       LCD, sent by lcd_refresh */
	uint16_t button_lamps;                              /* low byte the DJ/MUSIC lamp, high byte the << >> lamp: 0
	                                                       off, FF on, n blinking every n vertical blanks */
	uint8_t music_lamp_mode;                            /* the DJ/MUSIC lamp's byte of button_lamps last taken, to
	                                                       notice a change */
	uint8_t arrows_lamp_mode;                           /* the << >> lamp's byte of button_lamps last taken, to
	                                                       notice a change */
	uint8_t music_lamp_timer;                           /* vertical blanks left until the DJ/MUSIC lamp toggles */
	uint8_t arrows_lamp_timer;                          /* vertical blanks left until the << >> lamp toggles */
	uint8_t pad_F26[0xA];
	uint32_t dj_mouth_shapes;                           /* the mouth shapes still to show for the DJ's message being
	                                                       said; none when the DJ is quiet */
	uint8_t dj_mouth_frames;                            /* frames left of the DJ's mouth shape on the LCD, 3 each */
	uint8_t dj_face;                                    /* nonzero shows the DJ's face in the first two characters of
	                                                       the LCD */
	uint8_t pad_F36[0xA];
	uint32_t lcd_scroll_request;                        /* a text to scroll across the LCD, set by anyone who wants
	                                                       one; lcd_update takes it and clears it */
	union
	{
		uint32_t lcd_scroll;         /* next character of the text scrolling into the LCD; none once it is all in */
		uint32_t lcd_scroll_spaces;  /* spaces still to shift in after the scrolled text, to push it off the LCD */
	};
	uint8_t lcd_scroll_step;                            /* lcd_update's scroll: 0 shift a character in, 1 wait, 2
	                                                       shift a space in, 3 wait */
	uint8_t lcd_scroll_frames;                          /* frames left until the scroll's next shift, 5 each */
	uint8_t pad_F4A[0x6];
	uint16_t shown_speed;                               /* speed on the speedometer, km/h; the LCD's speed page shows
	                                                       it */
	int16_t maximum_speed;                              /* highest shown_speed of the race, km/h, for the LCD's Max.
	                                                       page */
	uint32_t speed_sum;                                 /* sum of the speeds in km/h of the frames the car moved, for
	                                                       the LCD's average */
	uint16_t speed_samples;                             /* frames added into speed_sum */
	uint8_t pad_F5A[0x26];
	uint32_t traffic_racer_list;                        /* the host record's racer_count followed by its race_order,
	                                                       kept by traffic_spawner_update */
	uint16_t visible_stretch_count;                     /* stretches of road the racers see, in visible_stretch_ends */
	uint16_t visible_stretch_ends[0x10];                /* top and bottom road positions of each stretch some racer
	                                                       sees, leader's first; traffic outside them all is removed */
	uint16_t traffic_draw_distance;                     /* draw_distance in segments: how far around a racer traffic
	                                                       is kept and drawn */
	uint8_t traffic_count;                              /* traffic vehicles alive; traffic_spawner_update starts no
	                                                       more at 32 */
	uint8_t pad_FA9[0x57];
	struct car car;                                     /* the state of this screen's own car; player_car points at
	                                                       it during the screen's task */
	uint16_t torque_curve_forces[0x600];                /* drive force by gear (256 values a gear) and speed / 256,
	                                                       built by player_car_build_torque_curves from the model's
	                                                       points */
	uint8_t crest_count;                                /* crests of the road noted while this frame's road was
	                                                       projected */
	uint8_t pad_1F01[0xF];
	uint16_t crest_layers[0x10];                        /* depth layer at which each crest of the road clips what is
	                                                       behind it, by crest; 3 in the entry after the last */
	uint16_t crest_heights[0x10];                       /* bottom clip line of each crest's layer: entry 0 the bottom
	                                                       of the screen, then each crest's height */
	uint8_t pad_1F50[0xB0];
	struct road_segment road_segments[0x80];            /* ring of 128 segments of the course built around the car */
	struct projected_segment projected_segments[0x80];  /* the road's segments as seen on the screen this frame, by
	                                                       segments from the view's window start */
	uint16_t road_buffer[0x300];                        /* in the race, the road's points on the screen for this
	                                                       frame and the last; in the car select, the turntable
	                                                       floor's 120 line offsets */
	uint8_t pad_3E00[0x200];
	union
	{
		struct sprite_place sprite_places[0x100];  /* ring of where road sprites were drawn, read the next frame to
		                                              place the in-between picture halfway */
		struct
		{
			uint16_t sprite_place_words[0x800];  /* sprite_places seen as 16-bit words, 8 a place, to read last
			                                        frame's size, position and image */
		};
	};
	union
	{
		struct depth_list depth_layers[0x201];  /* one chain of sprites per depth; finish_sprite_list links the first
		                                           416 into the screen's list */
		struct
		{
			uint8_t pad_5000[0x800];
			union
			{
				uint32_t route_map_signals;  /* bits the route map gives its objects: 0 down, 1 up, 2 right, 3 left,
				                                4 end, 5 map at its edge, 6 last leg, 7 standing */
				struct
				{
					uint8_t pad_5800[0x1];
					uint8_t title_logo_shine;  /* set for a frame when the first logo car leaves the title screen:
					                              the logo, its lines and the palms start their shine */
					int16_t kanji_text_units;  /* units digit of the text number picked in the unused viewer of kanji
					                              texts */
				};
			};
		};
	};
	int16_t kanji_text_tens;                            /* tens digit of the text number picked in the unused viewer
	                                                       of kanji texts */
	int16_t kanji_text_hundreds;                        /* hundreds digit of the text number picked in the unused
	                                                       viewer of kanji texts */
	uint8_t pad_5808[0x7F8];
};

/* the objects of a screen to run in one frame; run_objects walks this frame's and fills the next frame's */
struct object_list
{
	uint16_t count;          /* number of objects on the list */
	uint16_t objects[0x7F];  /* the objects on the list in running order; the C keeps them as pointers in the host
	                            part */
};

/* the objects of one screen: the list run_objects walks this frame, the one it builds for the next, which slots are
   used, and the objects themselves. pad_: bytes between the slots and the spare object that no code reads or writes
   by name */
struct object_area
{
	uint32_t frame_list;                   /* the list of this frame's objects, walked by run_objects; start_object
	                                          adds to it */
	uint32_t list_first;                   /* the first entry of this frame's list; run_objects works out list_end
	                                          from it */
	uint32_t next_frame_list;              /* the next frame's list, where run_objects puts the objects still alive */
	uint32_t list_end;                     /* the place just past this frame's list's last entry; nothing reads it */
	uint8_t slots[0x7C];                   /* one byte for each object slot: 0 free, 255 used */
	uint8_t pad_8C[0x74];
	struct object spare_object;            /* the object start_object hands out when every slot is used; it goes on
	                                          no list */
	struct object_list object_lists[0x2];  /* the two object lists, which take turns as this frame's and the next
	                                          frame's */
	struct object objects[0x7C];           /* the objects of the screen, one for each slot */
};

/* the calibrated travel of one wheel or pedal in the saved settings, set by the volume adjustment and used to scale
   the analog inputs */
struct volume_range
{
	uint8_t low;   /* lowest reading of the control; readings below it count as it */
	uint8_t high;  /* highest reading of the control; readings above it count as it */
};

/* the operator's settings and control calibration, saved in the EEPROM with a backup copy; the coin and game ones
   are taken from the master cabinet over the link. pad_: bytes of the settings that no C code names; they are
   checksummed and copied to the backup with the rest */
struct settings
{
	uint16_t checksum;                       /* CRC of the settings after it; load_settings restores the backup or
	                                            the defaults when it does not match */
	uint16_t eeprom_write_count;             /* saves made to the EEPROM, capped at 10000, where the test mode's EXIT
	                                            shows a caution */
	uint8_t flip_screen;                     /* nonzero: init_video and init_sprite_chip set the screens up flipped */
	uint8_t advertise_sound;                 /* nonzero: sounds play during the attract mode */
	uint8_t pad_06[0x2];
	uint8_t coins_per_credit;                /* coin units that make a credit */
	uint8_t first_chute_multiplier;          /* coins that one coin in a seat's first chute counts as */
	uint8_t second_chute_multiplier;         /* coins one second chute coin counts as; if equal to the first, the
	                                            second chute counts as the first, on its meter */
	uint8_t bonus_adder;                     /* coin units that earn one extra unit; 0 no bonus, 255 with free play */
	uint8_t coin_setting;                    /* coin/credit preset 0-25 (shown 1-26), 26 once set by hand */
	uint8_t free_play;                       /* nonzero: free play, no coins needed */
	uint8_t pad_0E[0xA];
	uint8_t stand_alone;                     /* 0 linked to the other cabinets, 1 stand-alone */
	uint8_t link_master;                     /* 1 this cabinet is the link's master, 0 a slave */
	uint8_t cabinet_id;                      /* cabinet number 0-3 (shown 1-4); its car numbers start at twice it */
	uint8_t isdn_mode;                       /* nonzero: the link goes over ISDN */
	uint8_t steering_wheel_reaction;         /* 1 the steering wheel motors are driven in the game, 0 off */
	uint8_t pad_1D[0xB];
	uint8_t game_difficulty;                 /* 0 easiest to 7 hardest (shown 1-8); added to the traffic level */
	uint8_t pad_29[0x1];
	int8_t time_difficulty[0x6];             /* seconds added to the time of each stage, -5 to +5: pre-stage, stages
	                                            1-4, final stage */
	struct volume_range volume_ranges[0x6];  /* calibration of the six controls: wheel, accelerator and brake of
	                                            monitor A, then of monitor B */
};

/* the settings memory as the game holds it: a mark, the program's signature, the settings and a backup copy of them;
   loaded and repaired by load_settings. pad_: two bytes after the signature that no code reads by name; they are
   saved and loaded with the block */
struct eeprom_contents
{
	uint32_t magic;                   /* the mark of a valid block, the letters S32A; load_settings gives the
	                                     defaults to any other */
	uint16_t signature;               /* crc16 of the program's signature text; load_settings brings back the
	                                     defaults when a new program differs */
	uint8_t pad_06[0x2];
	struct settings settings;         /* the settings in use, changed by the test mode and by the link's master */
	struct settings backup_settings;  /* the second copy of the settings, used by load_settings to repair a bad first
	                                     one */
};

/* eight bytes of an object_list, the step run_objects clears a list in; only its size is used */
struct object_list_block
{
	union
	{
		uint32_t low;    /* unused: run_objects uses only the structure's size */
		uint16_t count;  /* unused by this name: the list's count in its first block */
	};
	uint32_t high;  /* unused: run_objects uses only the structure's size */
};

/* the box around a road item, a traffic object or (from car_hit_box_sizes) a car model, relative to its place;
   hits.c tests it */
struct item_hit_box
{
	uint16_t along_start;   /* start of the box along the road in 128ths of a segment; with along_end also 0, scenery
	                           and traffic skip the hit check */
	uint16_t along_end;     /* end of the box along the road, in 128ths of a segment */
	uint16_t across_start;  /* the box's side toward negative road_x, across from the item's place */
	uint16_t across_end;    /* the box's side toward positive road_x, across from the item's place */
};

/* record of a row of identical sprites along the road (scenery, fork signs, animated scenery): read by
   road_row_start and road_row_start_copy when the object starts */
struct road_row_record
{
	uint16_t animation;           /* number of the animation of its sprites */
	uint16_t palette;             /* palette number of its sprites */
	uint8_t flags;                /* bits added to the object's flags; bit 6 mirrors the sprites */
	uint8_t size_table;           /* which list of sprite sizes by distance road_row_draw uses */
	uint8_t scale_shift;          /* shift of the road's scale that sizes the sprites, signed: positive larger,
	                                 negative smaller */
	int8_t side;                  /* road edge x_offset counts from: -1 or 1 one of the edges, 0 the centre */
	int16_t x_offset;             /* across the road from that edge or centre */
	int16_t y_offset;             /* height over the road, negative upward */
	uint16_t spacing;             /* segments from one item of the row to the next */
	uint16_t count;               /* items in the row */
	struct item_hit_box hit_box;  /* hit box of each item of the row; none when along_start and along_end are both 0 */
};

/* record of what crosses the road as the car comes near: camels and the like (road_crosser_update) and the kangaroos
   (kangaroo_update) */
struct road_crosser_record
{
	uint16_t animation;           /* number of the animation it has until it sets off */
	uint16_t crossing_animation;  /* number of the animation started when the car reaches the trigger, for the
	                                 crossing or hopping */
	uint16_t palette;             /* palette number of its sprite */
	uint8_t flags;                /* bits added to the object's flags; bit 6 mirrors the sprite */
	int8_t side;                  /* road edge (-1, 0, 1) x_offset counts from, for the draw modes that measure from
	                                 the edge */
	int16_t x_offset;             /* where it waits, across the road */
	uint16_t trigger_distance;    /* segments before its position at which the car sets it off */
	int16_t x_speed;              /* added to x_offset each frame while it crosses */
	uint8_t draw_mode;            /* which of draw_object's routines places it */
	uint8_t scale_shift;          /* shift of the road's scale that sizes the sprite, signed: positive larger,
	                                 negative smaller */
};

/* record of scenery that travels across the view as the car comes near (helicopters, birds, a train): read by
   moving_scenery_update */
struct moving_scenery_record
{
	uint16_t animation;         /* number of its animation */
	uint16_t palette;           /* palette number of its sprite */
	uint8_t flags;              /* bits added to the object's flags; bit 6 mirrors the sprite */
	uint8_t draw_mode;          /* which of draw_object's routines places it */
	uint8_t scale_shift;        /* shift of the road's scale that sizes the sprite, signed: positive larger, negative
	                               smaller */
	int8_t side;                /* road edge (-1, 0, 1) x_offset counts from, for the draw modes that measure from
	                               the edge */
	int16_t x_offset;           /* where it starts, across the road */
	int16_t y_offset;           /* height over the road where it starts, negative upward */
	uint16_t trigger_distance;  /* plus 16, the segments before its position that the car's view passes to set it
	                               moving */
	int16_t x_speed;            /* added to x_offset each frame it moves */
	int16_t y_speed;            /* added to y_offset each frame it moves, positive downward */
	int16_t road_speed;         /* segments added to its position each frame it moves */
};

/* record of the helicopter that dives over stage 4: read by swooping_helicopter_update when it starts */
struct swooping_helicopter_record
{
	uint16_t animation;         /* number of its animation */
	uint16_t palette;           /* palette number of its sprite */
	uint8_t flags;              /* bits added to the object's flags; bit 6 mirrors the sprite */
	uint8_t draw_mode;          /* which of draw_object's routines places it */
	uint8_t scale_shift;        /* shift of the road's scale that sizes the sprite, signed: positive larger, negative
	                               smaller */
	int8_t side;                /* road edge (-1, 0, 1) x_offset counts from, for the draw modes that measure from
	                               the edge */
	int16_t x_offset;           /* where it starts, across the road */
	int16_t y_offset;           /* height over the road where it starts, negative upward */
	uint16_t trigger_distance;  /* plus 16, the segments before its position that the car's view passes to start the
	                               dive */
	int16_t x_speed;            /* added to x_offset each frame after the dive */
	int16_t y_speed;            /* added to y_offset each frame after the dive, positive downward */
	int16_t road_speed;         /* segments added to its position each frame it flies */
	uint8_t dive_frames;        /* frames the dive lasts */
	int16_t dive_y_speed;       /* added to y_offset each frame of the dive, positive downward */
};

/* record of the START banner and its posts over the start line: read by start_gate_update when the object starts */
struct start_gate_record
{
	uint16_t animation;           /* number of its animation */
	uint16_t palette;             /* palette number at the start; without a hit box the countdown lights then replace
	                                 it */
	uint8_t flags;                /* bits added to the object's flags; bit 6 mirrors the sprite */
	uint8_t draw_mode;            /* which of draw_object's routines places it */
	uint8_t scale_shift;          /* shift of the road's scale that sizes the sprite, signed: positive larger,
	                                 negative smaller */
	int8_t side;                  /* road edge (-1, 0, 1) x_offset counts from, for the draw modes that measure from
	                                 the edge */
	int16_t x_offset;             /* across the road from that edge or centre */
	int16_t y_offset;             /* height over the road, negative upward */
	uint16_t spacing;             /* segments between items of a row; with count it sets the object's end_position */
	uint16_t count;               /* items of a row; with spacing it sets the object's end_position */
	struct item_hit_box hit_box;  /* hit box read by road_row_crash_check; none when along_start and along_end are
	                                 both 0 */
};

/* record of a man with a chequered flag: the one at the start (start_flagman_update) and those at the forks and the
   goal (flagman_update) */
struct flagman_record
{
	uint16_t animation;         /* number of the animation he stands with */
	uint16_t waving_animation;  /* number of the waving animation: from the race's start, or once a fork's or goal's
	                               flagman is in sight */
	uint16_t palette;           /* palette number of his sprite */
	int8_t side;                /* road side copied to the object; his draw mode does not use it */
	int16_t x_offset;           /* where he stands, across the road */
	int16_t y_offset;           /* height over the road, negative upward */
};

/* record of a balloon let go over the start line: read by start_balloon_update when the object starts */
struct start_balloon_record
{
	uint16_t animation;  /* number of its animation */
	uint16_t palette;    /* palette number of its sprite */
	int8_t side;         /* road side copied to the object; the balloon's draw mode does not use it */
	int16_t x_offset;    /* across the road at the start; it then drifts 8 a frame */
	int16_t y_offset;    /* height over the road at the start, negative upward; it then rises */
};

/* record of what flies back and forth over a goal with a repeated sound, such as Santa's sleigh: read by
   santa_sleigh_update */
struct santa_sleigh_record
{
	uint16_t animation;   /* number of its animation; it also picks the height, set by the code */
	uint16_t palette;     /* palette number of its sprite */
	uint8_t flags;        /* bits added to the object's flags; bit 6 mirrors the sprite */
	int8_t side;          /* road edge (-1, 0, 1) x_offset counts from, for the draw modes that measure from the edge */
	int16_t x_offset;     /* where it starts, across the road */
	int16_t x_speed;      /* added to x_offset each frame on the way out (leftward), taken from it on the way back */
	uint16_t sound;       /* number of the sound it makes every 15 frames */
	uint8_t draw_mode;    /* which of draw_object's routines places it */
	uint8_t scale_shift;  /* shift of the road's scale that sizes the sprite, signed: positive larger, negative
	                         smaller */
};

/* record of what runs back and forth before a goal's crowd (kangaroo, dragon, orca, bulls): read by the three
   goal_parade handlers */
struct goal_parade_record
{
	uint16_t animation;   /* number of its animation */
	uint16_t palette;     /* palette number of its sprite */
	uint8_t flags;        /* bits added to the object's flags; bit 6 mirrors the sprite */
	int8_t side;          /* road edge (-1, 0, 1) x_offset counts from, for the draw modes that measure from the edge */
	int16_t x_offset;     /* where it starts, across the road */
	int16_t x_speed;      /* added to x_offset each frame on the way out, taken from it on the way back; negative
	                         sets off left */
	uint8_t draw_mode;    /* which of draw_object's routines places it */
	uint8_t scale_shift;  /* shift of the road's scale that sizes the sprite, signed: positive larger, negative
	                         smaller */
};

/* record of a row of animated scenery at a goal that makes a sound (pandas, a cheering group): read by
   sounding_scenery_update */
struct sounding_scenery_record
{
	uint16_t animation;   /* number of the animation of its sprites */
	uint16_t palette;     /* palette number of its sprites */
	uint8_t flags;        /* bits added to the object's flags; bit 6 mirrors the sprites */
	uint8_t size_table;   /* which list of sprite sizes by distance road_row_draw uses */
	uint8_t scale_shift;  /* shift of the road's scale that sizes the sprites, signed: positive larger, negative
	                         smaller */
	int8_t side;          /* road edge x_offset counts from: -1 or 1 one of the edges, 0 the centre */
	int16_t x_offset;     /* across the road from that edge or centre */
	int16_t y_offset;     /* height over the road, negative upward */
	uint16_t spacing;     /* segments from one item of the row to the next */
	uint16_t count;       /* items in the row */
	uint16_t sound;       /* number of the sound made every 60 frames */
};

/* looks, sounds, weight and hit box of one kind of traffic, named by a traffic_record; read by traffic_car_start and
   traffic_figure_update */
struct traffic_sprite_record
{
	uint16_t animation;           /* animation it shows, a number in sprite_animations */
	uint16_t palette;             /* its colours, a number in sprite_palettes */
	uint8_t passing_sound;        /* sound requested when the car passes it or it passes the car */
	uint8_t hit_sound;            /* its own sound when the car hits it; 0 none */
	uint16_t weight;              /* weight against the screen car's in a crash */
	struct item_hit_box hit_box;  /* box it is hit with, along and across the road */
};

/* data of one background sprite, given to the backdrop objects through stage_background_object_lists and read by
   their start handlers */
struct backdrop_record
{
	uint32_t animation;          /* the sprite's animation, passed to animation_start */
	uint16_t palette;            /* the sprite's palette */
	uint16_t panorama_x;         /* the sprite's place along the background's panorama, taken from its scroll modulo
	                                1024 */
	uint16_t height;             /* how high up the background the sprite stands, in screen lines */
	uint16_t half_width;         /* half the sprite's width in screen dots, for backdrop_off_screen */
	uint32_t approach_distance;  /* road segments of approach a landmark has already when it starts, read only by
	                                backdrop_landmark_start */
};

/* the animation and palette of a sprite by car model: a record of turntable_car_looks and driver_couple_looks */
struct animation_palette
{
	uint16_t animation;  /* animation to start for that car model */
	uint16_t palette;    /* palette of the sprite; the entry countdown's ring takes the one 4 on */
};

/* a letter of WELCOME!: a record of welcome_letter_places, read by welcome_letter_show. pad_: a byte of the record
   nothing in the C reads or writes */
struct welcome_letter_place
{
	uint16_t x;      /* screen x of the letter */
	uint8_t letter;  /* frame of the font animation that shows the letter */
	uint8_t pad_03[0x1];
};

/* a piece of the car select's instructions: a record of select_instruction_pieces, read by select_car_heading_show */
struct select_instruction_piece
{
	uint16_t animation;  /* animation of the piece; 0 closes the list */
	uint16_t palette;    /* palette of the piece */
	uint16_t x;          /* screen x of the piece */
	uint16_t y;          /* screen y of the piece, before it rises */
};

/* a step of the path of the cars on the road behind the certificate and the entry countdown: how big the car is and
   where */
struct traffic_path_step
{
	uint16_t size;  /* width and height scale of the car at this step; 0 closes the path */
	uint16_t x;     /* screen x of the car; 150 - x for a car on the other side of the road */
	uint16_t y;     /* screen y of the car, in pixels */
};

/* where the car stops after the goal, one for each place in the race (goal_stops); read by player_car_update */
struct goal_stop
{
	uint16_t position;  /* segments past where the car was at the goal to stop at */
	int16_t x;          /* place across the road to steer to */
	uint16_t speed;     /* speed to ease to on the way, in the car's speed units */
};

/* how a car model crashes at one strength of impact, 16 impact units an entry, in its crash table; read by
   player_car_update */
struct crash_entry
{
	uint16_t animation[0x2];    /* the crash animation for each side of the hit (first row of view heights) */
	uint16_t speed_factor;      /* scenery hit: 256ths of the impact speed taken off as speed_change */
	uint16_t push[0x2];         /* scenery hit: the sideways_push for each side; car or traffic hit: the second one
	                               scales the push from the gap across */
	uint16_t bounce_speed;      /* upward speed the crash's bounce starts with */
	uint8_t hit_sound;          /* sound played at the hit */
	uint8_t crash_sound;        /* sound played 10 frames after the hit, none if 0 */
	uint16_t car_speed_factor;  /* car or traffic hit: 256ths of the speed difference, then scaled by the other's
	                               weight / 256, given as speed_change */
};

/* a car model's crash physics and, after them, its crash table; in car_crash_physics, loaded by
   player_car_load_crash_physics */
struct crash_physics
{
	uint16_t bounce_damping;             /* 256ths of the falling speed that bounce back up on landing */
	uint16_t speed_change_decay;         /* 256ths of speed_change kept each frame of the crash */
	uint16_t push_decay;                 /* 256ths of sideways_push kept each frame of the crash */
	uint16_t gravity;                    /* taken from bounce_speed each frame of the crash */
	struct crash_entry crash_entries[];  /* the model's crash table, by impact / 16 */
};

/* the gears of a car model and transmission (car_gear_lists); read by player_car_load_gears */
struct gear_list
{
	uint8_t top_gear;     /* the highest gear's number; the first gear is 0 */
	uint8_t first_ratio;  /* ratio of the first gear, the other gears' after it: the car's gear_ratios points here */
};

/* a point of a gear's torque curve; a gear's points end with one of negative speed; player_car_build_torque_curves
   interpolates them */
struct torque_point
{
	int16_t speed;   /* the point's place in the curve, one step for every 256 of the car's speed; negative ends the
	                    gear */
	uint16_t force;  /* torque at that speed */
};

/* a stretch of the surface beside the road on one side, in a stage's two lists; player_car_road_drag tests the
   wheels against it */
struct roadside_surface
{
	int16_t end;           /* segments from the stage's start where the stretch ends; -1 lasts to the next stage */
	uint16_t inner_edge;   /* first bound a wheel passes going out, across from the road's edge on that side, plus
	                          32768 */
	uint16_t outer_edge;   /* farther bound, across from the road's edge on that side, plus 32768 */
	uint8_t inner_effect;  /* wheel effect of a wheel past inner_edge */
	uint8_t outer_effect;  /* wheel effect of a wheel past outer_edge */
};

/* one sprite of an animation's picture: its flags, image sizes and place */
struct sprite_piece
{
	uint16_t attributes;  /* sprite flags, mirrored by the object's flags bits 6-7 */
	uint16_t sprite;      /* three times the number of its first entry in sprite_size_steps */
	int16_t y_offset;     /* y from the object's screen place, in pixels at full size */
	int16_t x_offset;     /* x from the object's screen place, in pixels at full size */
};

/* one picture of an animation, made of sprite pieces */
struct sprite_frame
{
	uint16_t piece_count;          /* number of pieces */
	struct sprite_piece pieces[];  /* the pieces, piece_count of them */
};

/* one size a sprite piece is drawn from: its image and the size drawn; a piece's steps follow one another in
   sprite_size_steps */
struct sprite_size_step
{
	uint16_t source_size;  /* size of the image itself, packed, copied into the sprite's entry */
	uint16_t rom_offset;   /* where the image is in the sprite graphics; road rows compare it with last frame's */
	uint16_t height;       /* height drawn in pixels, before the zoom (256 keeps it) */
	uint16_t height_bits;  /* bits added to the entry's height word */
	uint16_t width;        /* width drawn in pixels, before the zoom (256 keeps it) */
	uint16_t width_bits;   /* bits added to the entry's width word */
};

/* screen place of one piece of a checkpoint board row, listed by row in the board's places tables */
struct checkpoint_board_place
{
	uint16_t x;  /* screen x of the piece, to which checkpoint_board_draw_row adds the row's slide */
	uint16_t y;  /* screen y of the piece */
};

/* the two tile layers a screen does not show (the other screen's), by screen index in hidden_layer_pairs */
struct hidden_layer_pair
{
	uint8_t first_layer;   /* number of the mixer setting of the first hidden layer, cleared by init_mixer */
	uint8_t second_layer;  /* number of the mixer setting of the second hidden layer, cleared by init_mixer */
};

/* how one kind of screen fade begins; step_screen_fade copies it into the screen's fade_level, fade_step, fade_end
   and fade_channels */
struct screen_fade_start
{
	uint8_t level;     /* starting level, 6 bits signed: -32 black, 31 white */
	int8_t step;       /* added to the level each time the fade moves */
	uint8_t end;       /* level at which the fade stops */
	uint8_t channels;  /* which colours the level goes to: top bit red, then green, then blue */
};

/* a duration in days, hours, minutes and seconds, used only by the unused test_mode_duration_to_seconds and
   test_mode_split_minutes_seconds */
struct stored_duration
{
	uint8_t seconds;  /* seconds of the duration */
	uint8_t minutes;  /* minutes of the duration */
	uint8_t hours;    /* hours of the duration */
	uint16_t days;    /* days of the duration */
};

/* a bar of the unused bar picture, in bar_picture_bars; bar_picture_start makes an object of each */
struct bar_picture_bar
{
	uint32_t target;  /* the bar's place on the screen, x in the low half and y in the high half; a negative one ends
	                     the list */
	uint32_t scales;  /* the bar's width scale in the low half and height scale in the high half */
};

/* a course's default record in the program's data (default_course_records), which load_course_records takes when the
   machine keeps none */
struct course_record
{
	uint8_t model;      /* car model the record was set with, 0-7 */
	uint8_t name[0x3];  /* the three initials of the record holder */
	uint16_t time;      /* the record's time in hundredths of a second */
};

/* the demo race of one presented car, in attract_demo_races; read by game_mode_play */
struct demo_race_choice
{
	uint8_t stage;  /* number of the stage the demo race runs on */
	uint8_t model;  /* car model the demo race drives */
};

/* one screen's lamps in one step of the attract mode's lamp show, in attract_lamp_steps */
struct attract_lamp_step
{
	uint8_t checkpoint;  /* state of the CHECK POINT lamp in this step: 0 off, 2 on */
	uint8_t leader;      /* state of the RACE LEADER lamp in this step: 0 off, 8 on */
};

/* a place of the car along a leg of the map after the race, by the leg's progress; read by route_map_leg_car_show
   from its three tables. pad_: bytes of the record nothing in the C reads or writes */
struct route_map_leg_car_place
{
	uint16_t x;      /* x of the car in pixels; on legs 2-5 from the fork's place */
	uint16_t y;      /* y of the car in pixels; on legs 2-5 from the fork's place */
	uint16_t frame;  /* frame of the car's animation, which way it faces; only its low byte is used */
	uint8_t pad_06[0x2];
};

/* a text of a stage result line (stage_result_labels, stage_result_retire), drawn by stage_result_line_draw */
struct stage_result_text
{
	uint16_t attribute;       /* attribute the sprites of the text are drawn with */
	uint8_t characters[0x7];  /* the characters of the text, closed by 0 */
};

/* the text of a place, 1st to 8th (stage_result_places), drawn by stage_result_line_draw */
struct stage_result_place_text
{
	uint16_t attribute;       /* attribute the sprites of the place are drawn with */
	uint8_t characters[0x4];  /* the characters of the place, closed by 0 */
};

/* a picture of the close-up route map (route_map_landmarks): how it looks and where it stands; read by
   route_map_landmark_update. pad_: bytes of the record nothing in the C reads or writes */
struct route_map_landmark_record
{
	uint16_t animation;     /* animation of the picture */
	uint16_t palette;       /* palette the picture is drawn with */
	uint16_t width_scale;   /* width scale of the picture, 256 the whole size */
	uint16_t height_scale;  /* height scale of the picture, 256 the whole size */
	int16_t x_offset;       /* x from the route map's place, in pixels */
	int16_t y_offset;       /* y from the route map's place, in pixels */
	uint16_t half_rate;     /* 0 drawn every frame, 1 drawn and animated only every other frame */
	uint8_t pad_0E[0x2];
};

/* a timed sound of the lists of race_opening and stage_end_sounds; a time of 0 closes a list */
struct sound_cue
{
	uint8_t time;   /* when it plays: the opening's count for race_opening, frames after the previous sound for
	                   stage_end_sounds; 0 ends the list */
	uint8_t sound;  /* number of the sound requested */
};

/* one of the eight cars driving past on the title, in title_car_records; read by title_car_drive */
struct title_car_record
{
	uint16_t model;         /* car model 0-7: picks the picture and the riders */
	uint16_t palette;       /* palette of the car */
	uint16_t width_scale;   /* width scale of the car, 256 full size */
	uint16_t height_scale;  /* height scale of the car, 256 full size */
	uint16_t position;      /* starting x along the title cars' strip */
	uint16_t y;             /* screen y of the car */
	uint16_t speed;         /* pixels the car drives each frame */
	uint16_t depth_layer;   /* added to 399 to give the car's depth layer */
};

/* a line of 16 LCD characters held as four words: the boot line lcd_boot_text, copied to both screens by lcd_start
   and lcd_reset */
struct lcd_text_line
{
	uint32_t text_0_to_3;    /* characters 0-3 of the line, the first in the low byte */
	uint32_t text_4_to_7;    /* characters 4-7 of the line */
	uint32_t text_8_to_11;   /* characters 8-11 of the line */
	uint32_t text_12_to_15;  /* characters 12-15 of the line */
};

/* where a title sprite starts, in the places tables of the logo cars, the lines and the seagulls */
struct title_place
{
	uint16_t x;  /* starting x on the screen, in pixels */
	uint16_t y;  /* starting y on the screen, in pixels */
};

/* a picture an object shows: entries of title_pictures, ignition_key_prompt_pieces and demo_caption_pictures */
struct picture_record
{
	uint16_t animation;     /* animation of the picture */
	uint16_t palette;       /* palette of the picture */
	uint16_t width_scale;   /* width scale, 256 full size */
	uint16_t height_scale;  /* height scale, 256 full size */
	uint16_t x;             /* screen x of the picture */
	uint16_t y;             /* screen y of the picture */
	uint16_t depth_layer;   /* depth layer the picture is drawn on */
	uint16_t frames_left;   /* frames the picture stays on the screen; the title's pictures do not read it */
};

/* the word shown for a memory test result, an entry of memory_test_result_texts indexed by the result (not yet,
   testing, good, bad). pad_: the byte after the four characters, which nothing in the C reads or writes */
struct memory_test_result_text
{
	uint8_t colour;       /* high byte of the four text cells, giving their colour */
	uint8_t character_0;  /* first character of the word */
	uint8_t character_1;  /* second character of the word */
	uint8_t character_2;  /* third character of the word */
	uint8_t character_3;  /* fourth character of the word */
	uint8_t pad_05[0x1];
};

/* a coin/credit preset, an entry of coin_setting_records indexed by coin_setting */
struct coin_setting_record
{
	uint8_t coins;              /* coins per credit; negative makes the preset free play */
	uint8_t bonus;              /* bonus adder of the preset, 0 for none */
	uint8_t first_multiplier;   /* coins one coin of the first chute counts as */
	uint8_t second_multiplier;  /* coins one coin of the second chute counts as */
};

/* the link settings of a privilege mode, an entry of privilege_mode_settings indexed by test_mode_privilege_mode */
struct privilege_mode_setting
{
	uint8_t master;  /* value for link_master */
	uint8_t isdn;    /* value for isdn_mode */
};

/* one seat's coins and credits, counted by insert_coin and add_service_credit and spent by check_game_start. pad_:
   bytes of the record that nothing in the C reads or writes */
struct seat_credits
{
	uint8_t credits;           /* the seat's credits, up to 9 */
	uint8_t coin_units;        /* coin units counted toward the next credit, one credit for each coins_per_credit */
	uint8_t bonus_units;       /* coin units counted toward the next bonus unit, one for each bonus_adder; cleared
	                              when a credit starts a game */
	uint8_t pad_03[0x1];
	uint8_t bookkeeping_byte;  /* a byte saved in the bookkeeping beside the credits and read back by init_coins; no
	                              code counts with it */
	uint8_t bookkeeping_high;  /* the second byte saved with bookkeeping_byte by write_bookkeeping_credits; nothing
	                              sets it or reads it back */
	uint8_t pad_06[0x2];
};

/* the pulse of one coin meter, one record for each chute of each seat, driven by pulse_coin_meter every vertical
   blank */
struct coin_meter
{
	uint8_t frames_on;    /* vertical blanks left with the meter's output on; a pulse starts it at 6 */
	uint8_t frames_off;   /* vertical blanks left of the pause after the pulse, counted once frames_on is 0; a pulse
	                         starts it at 6 */
	uint8_t pulses_owed;  /* pulses still to give the meter: insert_coin adds one a coin, pulse_coin_meter takes one
	                         as it starts it */
};

/* a line of text of the program's data drawn with sprites by draw_text: screen place, attribute and characters */
struct sprite_text_record
{
	uint16_t x;            /* screen x of the first character, 8 pixels a character; a negative one ends
	                          staff_credits_texts */
	uint16_t y;            /* screen y of the text */
	uint16_t attribute;    /* attribute of the characters' sprites, added to text_sprite_palette */
	uint8_t characters[];  /* the characters of the line, closed by 0 */
};

/* a block of colours and its place in the palette, for queue_palette: the boot's and the scenes' palettes */
struct palette_block
{
	uint16_t place;      /* where in the screen's palette the colours go, in bytes */
	uint16_t length;     /* length of the colours in bytes, copied 32 at a time */
	uint16_t colours[];  /* the colours, five bits each of red, green and blue */
};

/* an item of a group of the turntable's scenery: a record of its item_list, read by turntable_scenery_show */
struct turntable_scenery_item
{
	uint16_t angle;   /* place round the turntable, 4096 a turn; negative closes the list */
	uint16_t radius;  /* distance from the turntable's centre, before turntable_radius_offset */
	int16_t height;   /* vertical place given to turntable_draw as down: larger is lower on the screen */
};

/* a seat's CHECK POINT or RACE LEADER lamp (checkpoint_lamps, leader_lamps), blinked and written out by update_lamps
   in the vertical blank */
struct lamp
{
	uint8_t state;   /* the lamp's output bit when on (2 CHECK POINT, 8 RACE LEADER), 0 off */
	uint8_t blinks;  /* times the lamp still has to toggle, 0 steady */
	uint8_t period;  /* vertical blanks between one toggle and the next */
	uint8_t timer;   /* vertical blanks until the next toggle */
};

/* offset of a part of a car (driver, passenger or spray) for one view of the car, scaled with it; both 0: the part
   is not drawn */
struct car_part_place
{
	uint16_t x;  /* x offset of the part from the car's place, at full size */
	uint16_t y;  /* y offset of the part from the car's place, at full size */
};

/* the page words of a screen's two background layers, written by set_up_background, race_background_update and the
   background animations. pad_: bytes between the two layers' page words, where the other screen's lie; nothing reads
   or writes them through this record */
struct tilemap_pages
{
	uint16_t upper_pages;         /* the first layer's two upper pages, a page number a byte */
	uint16_t lower_pages;         /* the first layer's two lower pages, a page number a byte */
	uint8_t pad_04[0x4];
	uint16_t second_upper_pages;  /* the second layer's two upper pages, set by set_up_background */
	uint16_t second_lower_pages;  /* the second layer's two lower pages, set by set_up_background */
};

/* the tile banks of a screen's two background layers, written by set_up_background and race_background_update. pad_:
   the byte between the two tile banks, the other screen's; nothing reads or writes it through this record */
struct tilemap_banks
{
	uint8_t tile_bank;         /* tile bank of the first layer */
	uint8_t pad_01[0x1];
	uint8_t second_tile_bank;  /* tile bank of the second layer, set by set_up_background */
};

/* one entry of the sprite list: a sprite, a jump to another entry, a clip command or the list's end */
struct sprite_entry
{
	uint16_t command;      /* the sprite's flags (mirroring among them), or a jump to another entry, or the list's
	                          end */
	uint16_t source_size;  /* size of the image itself, packed, from the size step */
	uint16_t height;       /* height drawn, with the size step's extra bits */
	uint16_t width;        /* width drawn, with the size step's extra bits and the screen's bit (sprite_screen_bit) */
	uint16_t y;            /* screen y of the sprite */
	uint16_t x;            /* screen x of the sprite */
	uint16_t image;        /* where the image is in the sprite graphics, low part */
	uint16_t palette;      /* its colour word */
};

/* a course's best run as the game keeps it in course_records, one a course: loaded from the backup, beaten by
   course_records_update */
struct kept_course_record
{
	uint8_t model;      /* car model 0-7 that set the record */
	uint8_t name[0x3];  /* the three letters of the record holder's name */
	uint16_t time;      /* the record time in hundredths of a second */
};

#pragma pack(pop)

/* the records of the program's data the loader makes as native structs (memory.ROM_LINK_RECORDS):
   their links the pointers the C keeps, their values at their C widths, laid out as the host does;
   the chips' bytes stay in the pieces, and table.c's game_record_kinds say where each member comes
   from */

/* one entry of a stage's stream of road objects (road_object_streams), read by road_object_stream_read as the road
   is built */
struct road_object_stream_entry
{
	int16_t position;                             /* segment from the stage's start; the entry is read once the road
	                                                 is built that far */
	uint16_t command;                             /* 0 start an object, 1 the stage's stream is over, 2 the last
	                                                 stream is over, 3 a fork */
	const struct road_object_stream_entry *next;  /* the entry that follows in the stream; after a fork's, the one
	                                                 with branch_streams */
	uint32_t handler;                             /* routine of the object to start */
	uint32_t parameter;                           /* the value given to the object as its parameter */
	const void *record;                           /* the program's data record given to the object, for the handlers
	                                                 that read one */
	/* streams of a fork's two branches (0 left, 1 right), in the entry after the fork command */
	const struct road_object_stream_entry *branch_streams[0x2];
};

/* record of a row of scenery whose palette cycles, for flashing lights: read by flashing_scenery_update when the
   object starts */
struct flashing_scenery_record
{
	uint16_t animation;               /* number of the animation of its sprites */
	const unaligned_int16 *palettes;  /* list of palette numbers, one a frame; a negative entry goes back that many
	                                     bytes */
	uint8_t flags;                    /* bits added to the object's flags; bit 6 mirrors the sprites */
	uint8_t size_table;               /* which list of sprite sizes by distance road_row_draw uses */
	uint8_t scale_shift;              /* shift of the road's scale that sizes the sprites, signed: positive larger,
	                                     negative smaller */
	int8_t side;                      /* road edge x_offset counts from: -1 or 1 one of the edges, 0 the centre */
	int16_t x_offset;                 /* across the road from that edge or centre */
	int16_t y_offset;                 /* height over the road, negative upward */
	uint16_t spacing;                 /* segments from one item of the row to the next */
	uint16_t count;                   /* items in the row */
	struct item_hit_box hit_box;      /* hit box of each item of the row; none when along_start and along_end are
	                                     both 0 */
};

/* record of the northern lights: read by aurora_update when the object starts */
struct aurora_record
{
	const unaligned_int16 *animations;  /* list of animation numbers shown in turn; a negative entry goes back that
	                                       many bytes */
	uint16_t palette;                   /* palette number of the lights */
	uint8_t flags;                      /* bits added to the object's flags */
	uint8_t animation_frames;           /* frames each animation of the list is shown */
};

/* one traffic object of a stage's list: its kind, place across the road and speed; read by traffic_car_start and
   traffic_figure_update */
struct traffic_record
{
	const struct traffic_sprite_record *sprite;  /* its kind's traffic_sprite_record */
	int16_t side;                                /* road edge x_offset is counted from: -1, 0 the centre, or 1 */
	int16_t x_offset;                            /* place across the road from that edge or the centre */
	int16_t speed;                               /* speed along the road, 128ths of a segment a frame */
};

/* one object of a stage's traffic list (stage_road_object_lists), started by traffic_spawner_update when it comes
   within the draw distance */
struct traffic_spawn_entry
{
	int16_t position;        /* segment from the stage's start where it appears; a negative one closes the list */
	uint16_t level;          /* started only when the spawner's traffic_level is not below it */
	uint32_t handler;        /* number of the function that runs the new object */
	uint32_t stop_distance;  /* segments it travels before it starts to stop (only the low 16 bits are used) */
	const void *record;      /* its traffic_record, or the traffic_line_record of a convoy's or team's leader */
};

/* record of the leader of a convoy or team: the spacing and the records of the vehicles behind it */
struct traffic_line_record
{
	uint32_t spacing;                               /* segments between one vehicle and the next */
	const struct traffic_record *const *followers;  /* traffic_record of each vehicle behind, closed by NULL, then
	                                                   the leader's own */
};

/* one message of the radio's DJ, in dj_messages: his voice and the mouth of his face on the LCD */
struct dj_message
{
	const uint8_t *mouth_shapes;  /* mouth shapes the face on the LCD shows while he talks, one every third frame,
	                                 closed by a negative byte */
	uint8_t sound;                /* sound requested for the voice */
};

/* a screen's tile layer setup for the car select: a record of car_select_tilemap_setups, read by car_select_run */
struct car_select_tilemap_setup
{
	uint16_t *scroll_x_address;                 /* where the first tile layer's horizontal scroll is set */
	uint16_t *scroll_y_address;                 /* where the first tile layer's vertical scroll is set */
	uint16_t *second_scroll_x_address;          /* where the second tile layer's horizontal scroll is set */
	uint16_t *second_scroll_y_address;          /* where the second tile layer's vertical scroll is set */
	uint16_t *rowscroll_address;                /* the screen's line scroll table */
	uint16_t *rowselect_address;                /* the screen's line select table */
	const struct background_setup *background;  /* background that set_up_background sets up for the car select */
	uint16_t video_register_bits;               /* bits car_select_run sets in the third word of the game's
	                                               video_registers after the background */
};

/* a group of the turntable's scenery: a record of turntable_scenery_groups, read by turntable_scenery_show */
struct turntable_scenery_group
{
	uint16_t animation;                              /* animation of the group's items */
	uint16_t palette;                                /* palette of the group's items */
	uint16_t size;                                   /* the top 4 bits are the object's size_step, the low 12 its
	                                                    size for turntable_draw */
	const struct turntable_scenery_item *item_list;  /* where the group's items stand, closed by a negative angle */
};

/* data of one palette_cycle, from stage_background_object_lists, read by palette_cycle_update */
struct palette_cycle_record
{
	uint16_t delay;                                 /* frames before the cycle's time starts to run */
	uint16_t frames_left;                           /* frames the cycle lasts after its delay; 0 for good */
	const struct palette_cycle_step *palette_list;  /* the list of palette_cycle_step it shows in turn */
	uint32_t step_frames;                           /* frames between one set of colours and the next; its low half
	                                                   is used */
};

/* one step of a palette cycle's list: a set of colours to queue, or the entry that sends the list back */
struct palette_cycle_step
{
	const struct palette_block_list *palettes;  /* the colour block list to queue; NULL marks the entry that goes
	                                               back */
	uint32_t bytes_back;                        /* in the going-back entry: minus four times the number of steps to
	                                               go back, counted from after this entry */
};

/* data of one sunset_fade, from stage_background_object_lists, read by sunset_fade_start */
struct sunset_fade_record
{
	uint32_t delay;                             /* frames to wait before the fades start */
	const struct palette_fade_list *fade_list;  /* the palette fades to start then */
};

/* one palette fade of a palette_fade_list, handed to start_palette_fade */
struct palette_fade_entry
{
	const uint16_t *from;     /* palette of 16 colours faded from; road_surface_fade_back fades toward it */
	const uint16_t *to;       /* palette of 16 colours faded to; road_surface_fade_back fades from it */
	uint16_t palette_offset;  /* where in the screen's palette the faded colours go, in bytes */
	uint8_t blocks;           /* how many 16-colour blocks from there get the faded colours */
	uint8_t period;           /* frames between two steps of the fade */
};

/* a list of palette fades started together: by start_palette_fades, road_surface_fade_back,
   race_background_fade_palettes or sunset_fade_start */
struct palette_fade_list
{
	uint32_t length;                         /* size of the list, 12 for each fade: divided by 12 it gives the number
	                                            of fades */
	const struct palette_fade_entry *fades;  /* the fades of the list */
};

/* how a car model drives, one a model (car_handlings); read by player_car_drive, player_car_engine and
   player_car_road_drag */
struct car_handling
{
	const int8_t *steering;    /* table of signed turns by the wheel's value / 8 */
	uint32_t off_road_drag;    /* 16ths the drag is multiplied by off the road or while slowed */
	int32_t spin_start_force;  /* net force from which the wheels start to spin */
	int32_t spin_end_force;    /* wheels already slipping go on spinning while the net force is at least this */
	int32_t spin_drive_force;  /* force that replaces the net force while the wheels spin */
	uint16_t half_width;       /* half the car's track: the wheels tested against the road's edges stand this far
	                              each side of road_x */
	int32_t brake_factor;      /* multiplies brake_pedal_curve's value into the brake's force */
	int32_t grip;              /* cornering (speed * steering) from which the car skids, either way */
	int32_t slide_factor;      /* scales the cornering past the grip into the slide */
};

/* the two lists of roadside surfaces of a stage, one in stage_roadside_surface_lists */
struct stage_roadside_surfaces
{
	const struct roadside_surface *first;   /* surfaces beside the edge toward positive road_x, the next taken as the
	                                           car passes each one's end */
	const struct roadside_surface *second;  /* surfaces beside the edge toward negative road_x */
};

/* one animation of sprite_animations: its speed, its pictures and the orders among them */
struct sprite_animation
{
	uint8_t frame_time;                        /* frames each picture lasts, taken by animation_start */
	const struct sprite_frame *const *frames;  /* the pictures in order; NULL where frame_orders gives an order
	                                              instead */
	const int32_t *frame_orders;               /* orders at the NULL pictures: 0 hold the last one, -1 back to the
	                                              first, -2 start the animation the next one numbers */
};

/* how finish_sprite_list ends a screen's sprite list and changes buffers, one record of sprite_list_switches */
struct sprite_list_switch
{
	struct sprite_entry *list;            /* start entry of the list just finished */
	struct sprite_entry *end_entry;       /* entry the finished chain jumps to at its end */
	struct sprite_entry *entry_2_target;  /* list that screen 1's jump entry is pointed at */
	struct sprite_entry *entry_3_target;  /* list that screen 2's jump entry is pointed at */
	uint16_t next_buffers;                /* next value of sprite_list_buffers */
	struct sprite_entry *next_list;       /* start entry of the next list to fill, put in sprite_list_last */
	struct sprite_entry *next_limit;      /* end of the next list's room, put in sprite_list_limit */
};

/* a record of a course's stream (stage_courses): a run of road or a command; read by player_car_extend_course,
   player_car_build_segment and init_screen */
struct course_entry
{
	int16_t length;                                  /* above 0 a run of that many segments; commands: 0 end, -1
	                                                    jump, -2 fork, -3 pitch to 0, -4 new stage, -5 heading to 0,
	                                                    -6 goal */
	const struct course_entry *next;                 /* the record read after this one; where a jump goes */
	int8_t pitch_step;                               /* run: change of pitch each segment, 4096 a turn */
	int8_t heading_step;                             /* run: change of heading each segment, 4096 a turn */
	uint8_t width_code;                              /* run: the road's width / 176, eased to along the segments */
	uint8_t road_event;                              /* run: event number put into each of its segments */
	uint8_t stage_level;                             /* new stage command: the stage's level, to screen
	                                                    built_stage_level */
	uint8_t stage;                                   /* new stage command: the stage's number, to screen built_stage */
	uint8_t branch_stages[0x2];                      /* record after a fork: the stage of each branch (0 left, 1
	                                                    right) */
	const struct course_entry *branch_courses[0x2];  /* record after a fork: where the course of each branch goes on
	                                                    (0 left, 1 right) */
};

/* what differs between the two screens' video and input hardware, by screen index in screen_hardware_records;
   init_screen copies it to the screen */
struct screen_hardware
{
	uint16_t sprite_screen_bit;  /* bit added to the width word of the screen's sprites, 0 for screen 1 */
	uint32_t palette_ram;        /* where the screen's palette is in the palette memory */
	uint32_t mixer;              /* where the screen's mixer settings are */
	uint32_t io_chip;            /* where the screen's cabinet inputs and outputs are */
};

/* the view's settings a screen starts with (screen_view_defaults, the first used); read by init_screen and
   player_car_update */
struct screen_view_default
{
	const uint16_t *draw_distances;  /* how far the road is drawn, by the number of cars racing, 128 to a segment */
	uint16_t eye_distance;           /* how far the eye stands back from the point the view is set on */
	uint16_t sprite_origin_x;        /* the screen's sprite_origin_x */
	uint16_t sprite_origin_y;        /* the screen's sprite_origin_y, also used to place the horizon */
	uint16_t view_pitch_bases[0x8];  /* by car model: the view's base pitch; fork_camera_update also takes its lift
	                                    height from it */
};

#pragma pack(push, 1)
/* a line of a test mode text, drawn by test_mode_draw_texts; the lines are chained and a null cell ends the text */
struct test_mode_text_line
{
	struct text_cell *cell;                  /* the text layer cell where the line starts; null ends the text */
	const struct test_mode_text_line *next;  /* the text's next line */
	uint8_t characters[];                    /* characters of the line, closed by 0; a negative byte changes the
	                                            colour of those after it */
};
#pragma pack(pop)

/* where set_up_background writes one screen's two background layers: their pages, tile banks, zoom, scrolls and
   mixer values (background_register_lists) */
struct background_registers
{
	struct tilemap_pages *pages_address;       /* the page words of the screen's two layers */
	struct tilemap_banks *tile_banks_address;  /* the tile banks of the screen's two layers */
	uint16_t *zoom_x_address;                  /* the first layer's x zoom, set to 512 for 1:1 */
	uint16_t *zoom_y_address;                  /* the first layer's y zoom, set to 512 for 1:1 */
	uint16_t *zoom_centre_x_address;           /* x of the first layer's zoom centre, set to 0 */
	uint16_t *zoom_centre_y_address;           /* y of the first layer's zoom centre, set to 0 */
	uint16_t *scroll_x_address;                /* the first layer's x scroll, set to 0 */
	uint16_t *scroll_y_address;                /* the first layer's y scroll, set to 0 */
	uint16_t *second_scroll_x_address;         /* the second layer's x scroll, set to 0 */
	uint16_t *second_scroll_y_address;         /* the second layer's y scroll, set to 0 */
	uint32_t video_mask;                       /* bits kept in video_registers[2]: clears the second layer's row
	                                              scroll and row select */
	uint16_t *mixer_address;                   /* the mixer values whose low four bits take priority and, two values
	                                              on, second_priority */
};

/* a still picture on a screen's two background layers, set up by set_up_background for the title, car select, name
   entry, route map and other scenes */
struct background_setup
{
	uint32_t pages;                                 /* page words of the first layer, upper pages in the low half */
	uint32_t second_pages;                          /* page words of the second layer, upper pages in the low half */
	uint8_t tile_bank;                              /* tile bank of the first layer */
	uint8_t second_tile_bank;                       /* tile bank of the second layer */
	uint8_t priority;                               /* the first layer's priority in the mixer; 0 off */
	uint8_t second_priority;                        /* the second layer's priority in the mixer; 0 off */
	const struct tile_page_entry *tile_pages;       /* the tile pages to load, passed to queue_tile_pages */
	const struct palette_block_list *palette_list;  /* the colour blocks to load, passed to queue_palette_list */
};

/* where a screen's tilemap settings for the ranking's picture are written, one set a screen
   (ranking_background_register_sets) */
struct ranking_background_registers
{
	uint8_t *tile_bank_address;          /* the first tilemap's tile bank */
	uint16_t *pages_address;             /* the first tilemap's two words of page numbers */
	uint16_t *scroll_x_address;          /* the first tilemap's x scroll */
	uint16_t *scroll_y_address;          /* the first tilemap's y scroll */
	uint16_t *zoom_x_address;            /* the first tilemap's x zoom */
	uint16_t *zoom_y_address;            /* the first tilemap's y zoom */
	uint16_t *zoom_center_x_address;     /* x of the first tilemap's zoom centre */
	uint16_t *zoom_center_y_address;     /* y of the first tilemap's zoom centre */
	uint16_t *cleared_scroll_x_address;  /* an x scroll set to 0 as the picture is loaded, before the starting scroll
	                                        is written */
	uint16_t *cleared_scroll_y_address;  /* a y scroll set to 0 as the picture is loaded, before the starting scroll
	                                        is written */
	uint16_t *second_scroll_x_address;   /* the second tilemap's x scroll */
	uint16_t *second_scroll_y_address;   /* the second tilemap's y scroll */
};

/* where a screen's settings for the route map's two tilemaps are written, one set a screen (route_map_register_sets) */
struct route_map_registers
{
	uint16_t *pages_address;                     /* the first tilemap's two words of page numbers */
	uint16_t *scroll_x_address;                  /* the first tilemap's x scroll */
	uint16_t *scroll_y_address;                  /* the first tilemap's y scroll */
	uint16_t *zoom_x_address;                    /* the first tilemap's x zoom */
	uint16_t *zoom_y_address;                    /* the first tilemap's y zoom */
	uint16_t *zoom_center_x_address;             /* x of the first tilemap's zoom centre */
	uint16_t *zoom_center_y_address;             /* y of the first tilemap's zoom centre */
	uint16_t *register_scroll_x_address;         /* a second place for the first tilemap's x scroll */
	uint16_t *register_scroll_y_address;         /* a second place for the first tilemap's y scroll */
	uint8_t *tile_bank_address;                  /* the first tilemap's tile bank */
	uint16_t *second_pages_address;              /* the second tilemap's two words of page numbers */
	uint16_t *second_scroll_x_address;           /* the second tilemap's x scroll */
	uint16_t *second_scroll_y_address;           /* the second tilemap's y scroll */
	uint16_t *second_register_scroll_x_address;  /* a second place for the second tilemap's x scroll */
	uint16_t *second_register_scroll_y_address;  /* a second place for the second tilemap's y scroll */
	uint8_t *second_tile_bank_address;           /* the second tilemap's tile bank */
};

/* what road_surface_start needs to set up the road layer of one screen (road_surface_layer_setups) */
struct road_surface_layer_setup
{
	uint16_t video_mask;          /* bits of video_registers[2] kept before video_bits are set */
	uint16_t video_bits;          /* bits set in video_registers[2] for the road layer */
	uint16_t *scroll_x_address;   /* the road layer's x scroll, set to 352 */
	uint16_t *scroll_y_address;   /* the road layer's y scroll, set to 0 */
	uint8_t *tile_bank_address;   /* the road layer's tile bank, set to 0 */
	uint16_t *page_register;      /* the road layer's page word, kept in road_surface.page_register */
	uint16_t *mixer_address;      /* the road layer's mixer value, whose low four bits are set to 8 */
	uint16_t *line_scroll_table;  /* the road layer's line scroll table */
	uint16_t *line_select_table;  /* the road layer's line select table */
};

/* what race_background_update needs to drive the background layer of one screen (race_background_layer_setups) */
struct race_background_layer_setup
{
	uint16_t *scroll_x_address;               /* the background layer's x scroll */
	uint16_t *scroll_y_address;               /* the background layer's y scroll */
	struct tilemap_banks *tile_bank_address;  /* the background layer's tile bank */
	struct tilemap_pages *page_word_address;  /* the background layer's page words */
	uint16_t *mixer_address;                  /* the background layer's mixer value, whose low four bits are set to 4 */
};

/* one of the eleven songs of the radio, in radio_songs; read by car_radio_song */
struct radio_song
{
	const struct song_title_record *title;  /* the song's title record, shown when it starts */
	uint8_t sound;                          /* sound requested to play the song */
};

/* a song or station title for the screen and the LCD, shown by song_title_show */
struct song_title_record
{
	uint16_t x;           /* screen x where the title stops */
	const uint8_t *text;  /* the title's text */
};

/* where one screen's two tilemaps are set, in title_screen_layer_setups; title_screen_update keeps them */
struct title_screen_layer_setup
{
	uint8_t *tile_bank_address;         /* where the first tilemap's tile bank is set */
	uint16_t *pages_address;            /* where the first tilemap's pages are set */
	uint16_t *scroll_x_address;         /* where the first tilemap's x scroll is set */
	uint16_t *scroll_y_address;         /* where the first tilemap's y scroll is set */
	uint8_t *second_tile_bank_address;  /* where the second tilemap's tile bank is set */
	uint16_t *second_pages_address;     /* where the second tilemap's pages are set */
	uint16_t *second_scroll_x_address;  /* where the second tilemap's x scroll is set */
	uint16_t *second_scroll_y_address;  /* where the second tilemap's y scroll is set */
};

/* a cue of the demo captions' timeline (timeline_1AFC0), read by demo_captions_run */
struct demo_caption_cue
{
	uint32_t frame;    /* frame of the demo captions at which the cue runs */
	uint32_t routine;  /* number of the caption routine to run at that frame */
};

/* a switch shown by the input test, an entry of input_test_switches; read on both monitors' inputs */
struct input_test_switch
{
	uint8_t port;              /* which input port of the cabinet's I/O holds the switch */
	uint8_t bit;               /* the switch's bit in that port, 0 when pressed */
	struct text_cell *cell_a;  /* cell of its On/Off on monitor A */
	struct text_cell *cell_b;  /* cell of its On/Off on monitor B */
};

/* the two text cells that show On or Off in the input and output tests */
struct text_cell_pair
{
	uint16_t characters[0x2];  /* characters of the left and right cell */
	uint16_t colours[0x2];     /* colours of the left and right cell */
};

/* an output of the output test, an entry of output_test_outputs, in cursor order; the list ends at a null cell */
struct output_test_output
{
	struct text_cell *cell;  /* cell where its On/Off is shown */
	uint8_t *variable;       /* the game's output bytes holding its bit, flipped by test_mode_output_test_toggle */
	uint8_t bit;             /* number of the bit, counted from the first byte of variable */
};

/* a digit of a record time in hundredths, an entry of time_digit_steps, used by test_mode_bookkeeping_draw_histogram */
struct time_digit_step
{
	uint32_t divisor;    /* hundredths that one unit of the digit is worth; a negative one ends the list */
	uint32_t cell_step;  /* text cells from this digit to the next */
};

/* where a coin from a chute is counted; each chute has one for being counted on its own and one for the two chutes
   counted as one */
struct coin_chute_variant
{
	struct seat_credits *credits;  /* the credits record of the seat that gets the coin */
	uint8_t *pulses_owed;          /* the pulses owed of the coin meter that counts this coin */
	uint16_t *counter;             /* the bookkeeping's count of coins that this coin adds to */
	uint8_t *coin_units;           /* the setting with the coin units a coin of this chute is worth */
	uint8_t event_code;            /* the number insert_coin writes to EVENT_CODE for each coin counted this way */
};

/* a coin chute's record in the program's data, one for each of the two chutes of each seat; read by insert_coin from
   update_coins */
struct coin_chute
{
	uint32_t switch_bit;                      /* the bit of the chute's coin switch in switches_released */
	uint8_t *coin_sounds;                     /* the seat's count of coin sounds waiting to play, one more for each
	                                             coin */
	struct coin_chute_variant variants[0x2];  /* how the coin counts: first with the chute on its own, second with
	                                             the chutes counted as one (chute_entry_offset) */
};

/* an entry of a list of packed blocks, for the unused unpack_list and queue_unpack_list; a negative entry ends the
   list */
struct packed_block_entry
{
	const uint8_t *source;  /* the block's packed data */
	uint32_t end;           /* the entry's first word as a number; negative ends the list */
	uint32_t destination;   /* place in the tile page memory to unpack the block to */
};

/* one tile page to unpack, in a list for unpack_tile_pages or queue_tile_pages, closed by a negative page */
struct tile_page_entry
{
	const uint8_t *packed;  /* the page's packed data; NULL in the closing entry an object builds */
	uint8_t page;           /* number of the tile page it is unpacked to; 128 or more closes the list */
};

#pragma pack(push, 1)
/* a string for the text layer with its cell and colour, printed by print_text_layer (the link check's messages among
   them) */
struct text_layer_record
{
	struct text_cell *cell;  /* cell of the string's first character */
	uint8_t colour;          /* colour of the string's cells */
	uint8_t character_high;  /* ninth bit of the string's characters, 0 or 1 */
	uint8_t characters[];    /* the characters' low eight bits, closed by 0 */
};
#pragma pack(pop)

#pragma pack(push, 1)
/* a string of 16-bit characters for the text layer, taken by the unused print_text_layer_halfwords */
struct text_layer_halfword_record
{
	struct text_cell *cell;  /* cell of the string's first character */
	uint8_t attribute;       /* high byte added to every cell of the string: colour and ninth character bit */
	uint16_t characters[];   /* 16-bit characters, closed by 0 */
};
#pragma pack(pop)

/* one block of a palette_block_list: 16 colours, where they go and how many times */
struct palette_block_entry
{
	const uint16_t *colours;  /* the 16 colours to copy */
	uint16_t place;           /* where in the screen's palette they go, in bytes */
	uint16_t blocks;          /* how many 16-colour blocks are written from there, each with the same 16 colours */
};

/* a list of colour blocks for queue_palette_list and upload_palette_list: the program's palettes and each
   palette_fade's own */
struct palette_block_list
{
	uint16_t length;                            /* length of the list, 8 for each block */
	uint16_t length_high;                       /* upper half of the length, read with it by upload_palette_list; no
	                                               code of the C writes it */
	const struct palette_block_entry *entries;  /* the blocks of the list */
};

/* one object of a list to start, read by race_background_start_objects and race_car_start_ending */
struct object_list_pair
{
	uint32_t handler;  /* the new object's handler */
	const void *data;  /* the new object's list_data, its family's record or link in the program's data */
};

/* a counted list of objects to start: the scenery of stage_background_object_lists and the actors of
   ending_actor_lists */
struct object_start_list
{
	uint32_t count;                        /* for scenery, the pairs' size at 8 each; for ending actors, the number
	                                          of pairs */
	const struct object_list_pair *pairs;  /* the handler and data of each object to start */
};

/* the road's colours at a change of background (background_road_palettes), read by race_background_update */
struct road_palette_record
{
	const struct palette_fade_list *road_fades;  /* the road's fade list from then on, kept in screen
	                                                road_palette_fades */
	const struct palette_fade_list *fades;       /* the palette fades started at once */
};

/* the road's colours at the start of a stage (stage_road_palettes), read by road_surface_start */
struct stage_road_palette_record
{
	const struct palette_fade_list *road_fades;  /* the road's fade list, kept in screen road_palette_fades */
	const struct palette_block_list *palettes;   /* the road's colour blocks, queued at once */
};

/* the kinds, by the number table.c's descriptors (game_record_kinds) and the loader (rom_view) know
   them by */
enum rom_record_kind
{
	ROM_RECORD_road_object_stream_entry,
	ROM_RECORD_flashing_scenery_record,
	ROM_RECORD_aurora_record,
	ROM_RECORD_traffic_record,
	ROM_RECORD_traffic_spawn_entry,
	ROM_RECORD_traffic_line_record,
	ROM_RECORD_dj_message,
	ROM_RECORD_car_select_tilemap_setup,
	ROM_RECORD_turntable_scenery_group,
	ROM_RECORD_palette_cycle_record,
	ROM_RECORD_palette_cycle_step,
	ROM_RECORD_sunset_fade_record,
	ROM_RECORD_palette_fade_entry,
	ROM_RECORD_palette_fade_list,
	ROM_RECORD_car_handling,
	ROM_RECORD_stage_roadside_surfaces,
	ROM_RECORD_sprite_animation,
	ROM_RECORD_sprite_list_switch,
	ROM_RECORD_course_entry,
	ROM_RECORD_screen_hardware,
	ROM_RECORD_screen_view_default,
	ROM_RECORD_test_mode_text_line,
	ROM_RECORD_background_registers,
	ROM_RECORD_background_setup,
	ROM_RECORD_ranking_background_registers,
	ROM_RECORD_route_map_registers,
	ROM_RECORD_road_surface_layer_setup,
	ROM_RECORD_race_background_layer_setup,
	ROM_RECORD_radio_song,
	ROM_RECORD_song_title_record,
	ROM_RECORD_title_screen_layer_setup,
	ROM_RECORD_demo_caption_cue,
	ROM_RECORD_input_test_switch,
	ROM_RECORD_text_cell_pair,
	ROM_RECORD_output_test_output,
	ROM_RECORD_time_digit_step,
	ROM_RECORD_coin_chute_variant,
	ROM_RECORD_coin_chute,
	ROM_RECORD_packed_block_entry,
	ROM_RECORD_tile_page_entry,
	ROM_RECORD_text_layer_record,
	ROM_RECORD_text_layer_halfword_record,
	ROM_RECORD_palette_block_entry,
	ROM_RECORD_palette_block_list,
	ROM_RECORD_remark_routines,
	ROM_RECORD_object_list_pair,
	ROM_RECORD_object_start_list,
	ROM_RECORD_road_palette_record,
	ROM_RECORD_stage_road_palette_record,
	ROM_RECORD_COUNT
};

_Static_assert(sizeof(struct object) == 0x100, "struct object has the size of the game's blocks");
_Static_assert(sizeof(struct car) == 0x300, "struct car has the size of the game's blocks");
_Static_assert(sizeof(struct screen) == 0x6000, "struct screen has the size of the game's blocks");
_Static_assert(offsetof(struct screen, mixer_values) == 0x160, "mixer_values at its place in struct screen");
_Static_assert(offsetof(struct screen, mixer_defaults) == 0x1B0, "mixer_defaults at its place in struct screen");
_Static_assert(offsetof(struct screen, progress) == 0x330, "progress at its place in struct screen");
_Static_assert(offsetof(struct screen, demo_record) == 0x490, "demo_record at its place in struct screen");
_Static_assert(offsetof(struct screen, car_hit_boxes) == 0x514, "car_hit_boxes at its place in struct screen");
_Static_assert(offsetof(struct screen, player_car_hit_box) == 0x5AE, "player_car_hit_box at its place in struct screen");
_Static_assert(offsetof(struct screen, views) == 0x600, "views at its place in struct screen");
_Static_assert(offsetof(struct screen, palette_uploads) == 0x904, "palette_uploads at its place in struct screen");
_Static_assert(offsetof(struct screen, unpack_queue) == 0xC00, "unpack_queue at its place in struct screen");
_Static_assert(offsetof(struct screen, car) == 0x1000, "car at its place in struct screen");
_Static_assert(offsetof(struct screen, road_segments) == 0x2000, "road_segments at its place in struct screen");
_Static_assert(offsetof(struct screen, projected_segments) == 0x3000, "projected_segments at its place in struct screen");
_Static_assert(offsetof(struct screen, sprite_places) == 0x4000, "sprite_places at its place in struct screen");
_Static_assert(offsetof(struct screen, depth_layers) == 0x5000, "depth_layers at its place in struct screen");
_Static_assert(sizeof(struct object_area) == 0x8000, "struct object_area has the size of the game's blocks");
_Static_assert(offsetof(struct object_area, spare_object) == 0x100, "spare_object at its place in struct object_area");
_Static_assert(offsetof(struct object_area, object_lists) == 0x200, "object_lists at its place in struct object_area");
_Static_assert(offsetof(struct object_area, objects) == 0x400, "objects at its place in struct object_area");
_Static_assert(sizeof(struct race_progress) == 0x160, "struct race_progress has the size of the game's blocks");
_Static_assert(sizeof(struct race) == 0x80, "struct race has the size of the game's blocks");
_Static_assert(offsetof(struct race, link_inputs) == 0x2C, "link_inputs at its place in struct race");
_Static_assert(offsetof(struct race, state) == 0x30, "state at its place in struct race");
_Static_assert(sizeof(struct race_state) == 0x50, "struct race_state has the size of the game's blocks");
_Static_assert(sizeof(struct eeprom_contents) == 0x80, "struct eeprom_contents has the size of the game's blocks");
_Static_assert(offsetof(struct eeprom_contents, settings) == 0x8, "settings at its place in struct eeprom_contents");
_Static_assert(offsetof(struct eeprom_contents, backup_settings) == 0x44, "backup_settings at its place in struct eeprom_contents");
_Static_assert(sizeof(struct settings) == 0x3C, "struct settings has the size of the game's blocks");
_Static_assert(offsetof(struct settings, volume_ranges) == 0x30, "volume_ranges at its place in struct settings");
_Static_assert(sizeof(struct object_list) == 0x100, "struct object_list has the size of the game's blocks");
_Static_assert(sizeof(struct object_list_block) == 0x8, "struct object_list_block has the size of the game's blocks");
_Static_assert(sizeof(struct road_row_record) == 0x18, "struct road_row_record has the size of the program ROM's records");
_Static_assert(offsetof(struct road_row_record, hit_box) == 0x10, "hit_box at its place in struct road_row_record");
_Static_assert(sizeof(struct road_crosser_record) == 0x10, "struct road_crosser_record has the size of the program ROM's records");
_Static_assert(sizeof(struct moving_scenery_record) == 0x14, "struct moving_scenery_record has the size of the program ROM's records");
_Static_assert(sizeof(struct swooping_helicopter_record) == 0x17, "struct swooping_helicopter_record has the size of the program ROM's records");
_Static_assert(sizeof(struct start_gate_record) == 0x18, "struct start_gate_record has the size of the program ROM's records");
_Static_assert(offsetof(struct start_gate_record, hit_box) == 0x10, "hit_box at its place in struct start_gate_record");
_Static_assert(sizeof(struct flagman_record) == 0xB, "struct flagman_record has the size of the program ROM's records");
_Static_assert(sizeof(struct start_balloon_record) == 0x9, "struct start_balloon_record has the size of the program ROM's records");
_Static_assert(sizeof(struct santa_sleigh_record) == 0xE, "struct santa_sleigh_record has the size of the program ROM's records");
_Static_assert(sizeof(struct goal_parade_record) == 0xC, "struct goal_parade_record has the size of the program ROM's records");
_Static_assert(sizeof(struct sounding_scenery_record) == 0x12, "struct sounding_scenery_record has the size of the program ROM's records");
_Static_assert(sizeof(struct traffic_sprite_record) == 0x10, "struct traffic_sprite_record has the size of the program ROM's records");
_Static_assert(offsetof(struct traffic_sprite_record, hit_box) == 0x8, "hit_box at its place in struct traffic_sprite_record");
_Static_assert(sizeof(struct backdrop_record) == 0x10, "struct backdrop_record has the size of the program ROM's records");
_Static_assert(sizeof(struct animation_palette) == 0x4, "struct animation_palette has the size of the program ROM's records");
_Static_assert(sizeof(struct welcome_letter_place) == 0x4, "struct welcome_letter_place has the size of the program ROM's records");
_Static_assert(sizeof(struct select_instruction_piece) == 0x8, "struct select_instruction_piece has the size of the program ROM's records");
_Static_assert(sizeof(struct traffic_path_step) == 0x6, "struct traffic_path_step has the size of the program ROM's records");
_Static_assert(sizeof(struct goal_stop) == 0x6, "struct goal_stop has the size of the program ROM's records");
_Static_assert(sizeof(struct crash_physics) == 0x8, "struct crash_physics has the size of the program ROM's records");
_Static_assert(sizeof(struct gear_list) == 0x2, "struct gear_list has the size of the program ROM's records");
_Static_assert(sizeof(struct torque_point) == 0x4, "struct torque_point has the size of the program ROM's records");
_Static_assert(sizeof(struct roadside_surface) == 0x8, "struct roadside_surface has the size of the program ROM's records");
_Static_assert(sizeof(struct sprite_frame) == 0x2, "struct sprite_frame has the size of the program ROM's records");
_Static_assert(sizeof(struct sprite_piece) == 0x8, "struct sprite_piece has the size of the program ROM's records");
_Static_assert(sizeof(struct sprite_size_step) == 0xC, "struct sprite_size_step has the size of the program ROM's records");
_Static_assert(sizeof(struct checkpoint_board_place) == 0x4, "struct checkpoint_board_place has the size of the program ROM's records");
_Static_assert(sizeof(struct item_hit_box) == 0x8, "struct item_hit_box has the size of the program ROM's records");
_Static_assert(sizeof(struct hidden_layer_pair) == 0x2, "struct hidden_layer_pair has the size of the program ROM's records");
_Static_assert(sizeof(struct screen_fade_start) == 0x4, "struct screen_fade_start has the size of the program ROM's records");
_Static_assert(sizeof(struct stored_duration) == 0x5, "struct stored_duration has the size of the game's blocks");
_Static_assert(sizeof(struct bar_picture_bar) == 0x8, "struct bar_picture_bar has the size of the program ROM's records");
_Static_assert(sizeof(struct course_record) == 0x6, "struct course_record has the size of the program ROM's records");
_Static_assert(sizeof(struct demo_race_choice) == 0x2, "struct demo_race_choice has the size of the program ROM's records");
_Static_assert(sizeof(struct attract_lamp_step) == 0x2, "struct attract_lamp_step has the size of the program ROM's records");
_Static_assert(sizeof(struct route_map_leg_car_place) == 0x8, "struct route_map_leg_car_place has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_result_text) == 0x9, "struct stage_result_text has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_result_place_text) == 0x6, "struct stage_result_place_text has the size of the program ROM's records");
_Static_assert(sizeof(struct route_map_landmark_record) == 0x10, "struct route_map_landmark_record has the size of the program ROM's records");
_Static_assert(sizeof(struct sound_cue) == 0x2, "struct sound_cue has the size of the program ROM's records");
_Static_assert(sizeof(struct title_car_record) == 0x10, "struct title_car_record has the size of the program ROM's records");
_Static_assert(sizeof(struct lcd_text_line) == 0x10, "struct lcd_text_line has the size of the program ROM's records");
_Static_assert(sizeof(struct mixer_register_set) == 0x50, "struct mixer_register_set has the size of the game's blocks");
_Static_assert(sizeof(struct title_place) == 0x4, "struct title_place has the size of the program ROM's records");
_Static_assert(sizeof(struct picture_record) == 0x10, "struct picture_record has the size of the program ROM's records");
_Static_assert(sizeof(struct memory_test_result_text) == 0x6, "struct memory_test_result_text has the size of the program ROM's records");
_Static_assert(sizeof(struct coin_setting_record) == 0x4, "struct coin_setting_record has the size of the program ROM's records");
_Static_assert(sizeof(struct privilege_mode_setting) == 0x2, "struct privilege_mode_setting has the size of the program ROM's records");
_Static_assert(sizeof(struct palette_upload) == 0x4, "struct palette_upload has the size of the game's blocks");
_Static_assert(sizeof(struct road_segment) == 0x20, "struct road_segment has the size of the game's blocks");
_Static_assert(sizeof(struct view) == 0x20, "struct view has the size of the game's blocks");
_Static_assert(sizeof(struct projected_segment) == 0x10, "struct projected_segment has the size of the game's blocks");
_Static_assert(sizeof(struct seat_credits) == 0x8, "struct seat_credits has the size of the game's blocks");
_Static_assert(sizeof(struct coin_meter) == 0x3, "struct coin_meter has the size of the game's blocks");
_Static_assert(sizeof(struct seat_inputs) == 0x4, "struct seat_inputs has the size of the game's blocks");
_Static_assert(sizeof(struct unpack_request) == 0x8, "struct unpack_request has the size of the game's blocks");
_Static_assert(sizeof(struct sprite_text_record) == 0x6, "struct sprite_text_record has the size of the program ROM's records");
_Static_assert(sizeof(struct palette_block) == 0x4, "struct palette_block has the size of the program ROM's records");
_Static_assert(sizeof(struct depth_list) == 0x4, "struct depth_list has the size of the game's blocks");
_Static_assert(sizeof(struct volume_range) == 0x2, "struct volume_range has the size of the game's blocks");
_Static_assert(sizeof(struct turntable_scenery_item) == 0x6, "struct turntable_scenery_item has the size of the program ROM's records");
_Static_assert(sizeof(struct lamp) == 0x4, "struct lamp has the size of the game's blocks");
_Static_assert(sizeof(struct car_hit_box) == 0x12, "struct car_hit_box has the size of the game's blocks");
_Static_assert(sizeof(struct crash_entry) == 0x10, "struct crash_entry has the size of the program ROM's records");
_Static_assert(sizeof(struct car_part_place) == 0x4, "struct car_part_place has the size of the program ROM's records");
_Static_assert(sizeof(struct sprite_place) == 0x10, "struct sprite_place has the size of the game's blocks");
_Static_assert(sizeof(struct tilemap_pages) == 0xC, "struct tilemap_pages has the size of the game's blocks");
_Static_assert(sizeof(struct tilemap_banks) == 0x3, "struct tilemap_banks has the size of the game's blocks");
_Static_assert(sizeof(struct race_car_rider) == 0x10, "struct race_car_rider has the size of the game's blocks");
_Static_assert(sizeof(struct race_car_spray) == 0x10, "struct race_car_spray has the size of the game's blocks");
_Static_assert(sizeof(struct sprite_entry) == 0x10, "struct sprite_entry has the size of the board's memory");
_Static_assert(sizeof(struct sprite_clip_command) == 0x10, "struct sprite_clip_command has the size of the game's blocks");
_Static_assert(sizeof(struct time_text) == 0xE, "struct time_text has the size of the game's blocks");
_Static_assert(sizeof(struct name_text) == 0xA, "struct name_text has the size of the game's blocks");
_Static_assert(sizeof(struct row_time) == 0x8, "struct row_time has the size of the game's blocks");
_Static_assert(sizeof(struct time_digit) == 0x8, "struct time_digit has the size of the game's blocks");
_Static_assert(sizeof(struct kept_course_record) == 0x6, "struct kept_course_record has the size of the game's blocks");

#define OBJECT(address) ((struct object *)ram(address))
#define CAR(address) ((struct car *)ram(address))
#define SCREEN(address) ((struct screen *)ram(address))
#define OBJECT_AREA(address) ((struct object_area *)ram(address))
#define RACE_PROGRESS(address) ((struct race_progress *)ram(address))
#define RACE(address) ((struct race *)ram(address))
#define RACE_STATE(address) ((struct race_state *)ram(address))
#define EEPROM_CONTENTS(address) ((struct eeprom_contents *)ram(address))
#define SETTINGS(address) ((struct settings *)ram(address))
#define OBJECT_LIST(address) ((struct object_list *)ram(address))
#define OBJECT_LIST_BLOCK(address) ((struct object_list_block *)ram(address))
#define ROAD_ROW_RECORD(address) ((const struct road_row_record *)data_at(address))
#define FLASHING_SCENERY_PALETTES(address) ((const unaligned_int16 *)data_at(address))
#define AURORA_ANIMATIONS(address) ((const unaligned_int16 *)data_at(address))
#define ROAD_CROSSER_RECORD(address) ((const struct road_crosser_record *)data_at(address))
#define MOVING_SCENERY_RECORD(address) ((const struct moving_scenery_record *)data_at(address))
#define SWOOPING_HELICOPTER_RECORD(address) ((const struct swooping_helicopter_record *)data_at(address))
#define START_GATE_RECORD(address) ((const struct start_gate_record *)data_at(address))
#define FLAGMAN_RECORD(address) ((const struct flagman_record *)data_at(address))
#define START_BALLOON_RECORD(address) ((const struct start_balloon_record *)data_at(address))
#define SANTA_SLEIGH_RECORD(address) ((const struct santa_sleigh_record *)data_at(address))
#define GOAL_PARADE_RECORD(address) ((const struct goal_parade_record *)data_at(address))
#define SOUNDING_SCENERY_SOUND(address) ((const uint16_t *)data_at(address))
#define SOUNDING_SCENERY_RECORD(address) ((const struct sounding_scenery_record *)data_at(address))
#define TRAFFIC_SPRITE_RECORD(address) ((const struct traffic_sprite_record *)data_at(address))
#define TRAFFIC_LINE_FOLLOWERS(address) ((const uint32_t *)data_at(address))
#define BACKDROP_RECORD(address) ((const struct backdrop_record *)data_at(address))
#define ANIMATION_PALETTE(address) ((const struct animation_palette *)data_at(address))
#define WELCOME_LETTER_PLACE(address) ((const struct welcome_letter_place *)data_at(address))
#define SELECT_INSTRUCTION_PIECE(address) ((const struct select_instruction_piece *)data_at(address))
#define TRAFFIC_PATH_STEP(address) ((const struct traffic_path_step *)data_at(address))
#define LCD_TEXT_CHARACTERS(address) ((const uint8_t *)data_at(address))
#define GOAL_ACTOR_SCRIPT_WORDS(address) ((const uint16_t *)data_at(address))
#define GRID_SEGMENTS(address) ((const uint16_t *)data_at(address))
#define GRID_ROAD_PLACES(address) ((const uint32_t *)data_at(address))
#define GOAL_STOP(address) ((const struct goal_stop *)data_at(address))
#define CRASH_PHYSICS(address) ((const struct crash_physics *)data_at(address))
#define WHEEL_STEERING(address) ((const int8_t *)data_at(address))
#define GEAR_LIST(address) ((const struct gear_list *)data_at(address))
#define TORQUE_POINT(address) ((const struct torque_point *)data_at(address))
#define ROADSIDE_SURFACE(address) ((const struct roadside_surface *)data_at(address))
#define OBJECT_PALETTE_STEPS(address) ((const int16_t *)data_at(address))
#define SPRITE_ANIMATION_POINTER(address) ((const uint32_t *)data_at(address))
#define SPRITE_FRAME(address) ((const struct sprite_frame *)data_at(address))
#define SPRITE_PIECE(address) ((const struct sprite_piece *)data_at(address))
#define SPRITE_SIZE_STEP(address) ((const struct sprite_size_step *)data_at(address))
#define SPRITE_PALETTE_WORDS(address) ((const uint16_t *)data_at(address))
#define SPRITE_PALETTE_POINTER(address) ((const uint32_t *)data_at(address))
#define CAR_GEAR_RATIOS(address) ((const uint8_t *)data_at(address))
#define CHECKPOINT_BOARD_PLACE(address) ((const struct checkpoint_board_place *)data_at(address))
#define SPRITE_LIST_SWITCH_POINTER(address) ((const uint32_t *)data_at(address))
#define ITEM_HIT_BOX(address) ((const struct item_hit_box *)data_at(address))
#define COURSE_POINTER(address) ((const uint32_t *)data_at(address))
#define ROAD_PROJECTION_PATTERN(address) ((const uint8_t *)data_at(address))
#define BLANK_PLACE_WORDS(address) ((const uint16_t *)data_at(address))
#define ROAD_ROW_SIZE_STEPS(address) ((const uint8_t *)data_at(address))
#define ROAD_ROW_SIZE_STEPS_POINTER(address) ((const uint32_t *)data_at(address))
#define ROAD_ROW_SIZE_SHIFTS(address) ((const int8_t *)data_at(address))
#define ROAD_ROW_SIZE_SHIFTS_POINTER(address) ((const uint32_t *)data_at(address))
#define SCREEN_HARDWARE_POINTER(address) ((const uint32_t *)data_at(address))
#define DRAW_DISTANCE_LIST(address) ((const uint16_t *)data_at(address))
#define SPRITE_CONTROL_VALUES(address) ((const uint8_t *)data_at(address))
#define HIDDEN_LAYER_PAIR(address) ((const struct hidden_layer_pair *)data_at(address))
#define SCREEN_FADE_START(address) ((const struct screen_fade_start *)data_at(address))
#define TEXT_FONT_ROWS(address) ((const uint8_t *)data_at(address))
#define TEXT_CHARACTERS(address) ((const uint8_t *)data_at(address))
#define TEST_MODE_TEXT_CHARACTERS(address) ((const uint8_t *)data_at(address))
#define STORED_DURATION(address) ((struct stored_duration *)ram(address))
#define FIRST_ATTRACT_CARS(address) ((const uint8_t *)data_at(address))
#define BAR_PICTURE_BAR(address) ((const struct bar_picture_bar *)data_at(address))
#define STAFF_CREDITS_CODE_CONTROLS(address) ((const uint8_t *)data_at(address))
#define CAR_NAME_LETTERS(address) ((const uint8_t *)data_at(address))
#define COURSE_RECORD(address) ((const struct course_record *)data_at(address))
#define REJECTED_NAMES(address) ((const uint32_t *)data_at(address))
#define DEMO_RACE_CHOICE(address) ((const struct demo_race_choice *)data_at(address))
#define ATTRACT_LAMP_STEP(address) ((const struct attract_lamp_step *)data_at(address))
#define ROUTE_MAP_LEG_CAR_PLACE(address) ((const struct route_map_leg_car_place *)data_at(address))
#define STAGE_RESULT_TEXT(address) ((const struct stage_result_text *)data_at(address))
#define STAGE_RESULT_PLACE_TEXT(address) ((const struct stage_result_place_text *)data_at(address))
#define ROUTE_MAP_LANDMARK_RECORD(address) ((const struct route_map_landmark_record *)data_at(address))
#define SOUND_CUE(address) ((const struct sound_cue *)data_at(address))
#define ROAD_TILES_CHANGE_BYTES(address) ((const uint8_t *)data_at(address))
#define BACKGROUND_PAGE_WORD_STEPS(address) ((const uint32_t *)data_at(address))
#define PALETTE_COLOURS(address) ((const uint16_t *)data_at(address))
#define TITLE_WAVE_FRAMES(address) ((const uint16_t *)data_at(address))
#define TITLE_CAR_RECORD(address) ((const struct title_car_record *)data_at(address))
#define LCD_TEXT_LINE(address) ((const struct lcd_text_line *)data_at(address))
#define LCD_CHARACTER_ROWS(address) ((const uint8_t *)data_at(address))
#define DJ_MOUTH_SHAPE_NUMBERS(address) ((const uint8_t *)data_at(address))
#define MIXER_REGISTER_SET(address) ((struct mixer_register_set *)ram(address))
#define TITLE_PLACE(address) ((const struct title_place *)data_at(address))
#define PICTURE_RECORD(address) ((const struct picture_record *)data_at(address))
#define TITLE_LOGO_PALETTES(address) ((const uint16_t *)data_at(address))
#define KANJI_TEXT(address) ((const int16_t *)data_at(address))
#define KANJI_CHARACTER_ROWS(address) ((const uint8_t *)data_at(address))
#define TEST_MODE_CELLS(address) ((const uint16_t *)data_at(address))
#define MEMORY_TEST_RESULT_TEXT(address) ((const struct memory_test_result_text *)data_at(address))
#define TEST_MODE_CHARACTERS(address) ((const uint8_t *)data_at(address))
#define TEST_MODE_SETTING_PLACES(address) ((const uint8_t *)data_at(address))
#define COIN_SETTING_RECORD(address) ((const struct coin_setting_record *)data_at(address))
#define PRIVILEGE_MODE_SETTING(address) ((const struct privilege_mode_setting *)data_at(address))
#define PALETTE_UPLOAD(address) ((struct palette_upload *)ram(address))
#define CHECKED_BYTES(address) ((const uint8_t *)data_at(address))
#define BOARD_CAR_IMAGES(address) ((uint32_t *)ram(address))
#define ROAD_SEGMENT(address) ((struct road_segment *)ram(address))
#define VIEW(address) ((struct view *)ram(address))
#define PROJECTED_SEGMENT(address) ((struct projected_segment *)ram(address))
#define SEAT_CREDITS(address) ((struct seat_credits *)ram(address))
#define COIN_METER(address) ((struct coin_meter *)ram(address))
#define SEAT_INPUTS(address) ((struct seat_inputs *)ram(address))
#define LINK_BYTES(address) ((uint8_t *)board_byte(address))
#define UNPACK_REQUEST(address) ((struct unpack_request *)ram(address))
#define PACKED_BYTES(address) ((const uint8_t *)data_at(address))
#define TEXT_HALFWORD_CHARACTERS(address) ((const unaligned_uint16 *)data_at(address))
#define SPRITE_TEXT_RECORD(address) ((const struct sprite_text_record *)data_at(address))
#define PALETTE_BLOCK(address) ((const struct palette_block *)data_at(address))
#define DEPTH_LIST(address) ((struct depth_list *)ram(address))
#define OBJECT_HANDLERS(address) ((const uint32_t *)data_at(address))
#define VOLUME_RANGE(address) ((struct volume_range *)ram(address))
#define COIN_SETTING_DESCRIPTION(address) ((const uint8_t *)data_at(address))
#define TURNTABLE_SCENERY_ITEM(address) ((const struct turntable_scenery_item *)data_at(address))
#define LAMP(address) ((struct lamp *)ram(address))
#define CAR_HIT_BOX(address) ((struct car_hit_box *)ram(address))
#define CRASH_ENTRY(address) ((const struct crash_entry *)data_at(address))
#define CAR_PART_PLACE(address) ((const struct car_part_place *)data_at(address))
#define CHECKPOINT_PASSES(address) ((uint8_t *)ram(address))
#define OBJECT_WORDS(address) ((uint32_t *)ram(address))
#define LIST_ENTRIES(address) ((uint16_t *)ram(address))
#define OBJECT_SLOT_FLAGS(address) ((uint8_t *)ram(address))
#define PLAYER_CAR_NUMBERS(address) ((uint8_t *)ram(address))
#define SEEN_RECORD_SERIALS(address) ((uint8_t *)ram(address))
#define RACE_RECORD_WORDS(address) ((uint32_t *)ram(address))
#define RACE_RECORD_BYTES(address) ((uint8_t *)ram(address))
#define STAGE_LENGTH_LIST(address) ((uint16_t *)ram(address))
#define MIXER_COLOUR_OFFSETS(address) ((uint16_t *)ram(address))
#define PALETTE_FADE_COLOURS(address) ((uint16_t *)ram(address))
#define PALETTE_FADE_DIFFERENCES(address) ((int8_t *)ram(address))
#define BACKGROUND_FADES(address) ((uint32_t *)ram(address))
#define UNPACKED_BYTES(address) ((uint8_t *)board_byte(address))
#define TEXT_LAYER_CELLS(address) ((struct text_cell *)board(address))
#define TEXT_LAYER_FONT_WORDS(address) ((uint16_t *)board(address))
#define BOOT_REGISTER_VALUES(address) ((const uint8_t *)data_at(address))
#define CLEARED_RAM_WORDS(address) ((uint32_t *)ram(address))
#define PORT_OUTPUT_BITS(address) ((uint8_t *)ram(address))
#define VBLANK_COUNT(address) ((uint8_t *)ram(address))
#define VIDEO_REGISTER_VALUES(address) ((uint16_t *)board(address))
#define SPRITE_PLACE(address) ((struct sprite_place *)ram(address))
#define OBJECT_LINKS(address) ((uint16_t *)ram(address))
#define TILEMAP_PAGES(address) ((struct tilemap_pages *)ram(address))
#define TILEMAP_BANKS(address) ((struct tilemap_banks *)ram(address))
#define FADE_OBJECTS(address) ((uint32_t *)ram(address))
#define STRETCH_ENDS(address) ((uint16_t *)ram(address))
#define LINE_TABLE_VALUES(address) ((uint16_t *)board(address))
#define CHIP_TEST_RESULTS(address) ((uint8_t *)ram(address))
#define PROGRAM_HALFWORDS(address) ((const uint16_t *)data_at(address))
#define ANALOG_POSITIONS(address) ((uint8_t *)ram(address))
#define TILE_PIXEL_WORDS(address) ((uint16_t *)board(address))
#define PLAYER_PLACE(address) ((uint8_t *)ram(address))
#define RACER_NUMBERS(address) ((uint8_t *)ram(address))
#define OBJECT_TILE_PAGES(address) ((uint32_t *)ram(address))
#define COURSE_RECORD_BYTES(address) ((uint8_t *)ram(address))
#define FLOOR_LINE_OFFSETS(address) ((uint16_t *)ram(address))
#define NAME_LETTERS(address) ((uint8_t *)ram(address))
#define ITEM_PLACE_WORDS(address) ((uint16_t *)ram(address))
#define ROAD_POINTS(address) ((uint16_t *)ram(address))
#define TILE_PAGE_PLACES(address) ((uint32_t *)ram(address))
#define ROAD_PAGE_TABLE_BYTES(address) ((uint8_t *)ram(address))
#define TILES_CHANGE_FLAGS(address) ((uint8_t *)ram(address))
#define PAGE_SELECT(address) ((uint16_t *)ram(address))
#define VIDEO_REGISTER_WORDS(address) ((uint16_t *)ram(address))
#define TILE_BANK_VALUES(address) ((uint8_t *)ram(address))
#define MIXER_REGISTER_COPIES(address) ((uint16_t *)ram(address))
#define RACE_CAR_RIDER(address) ((struct race_car_rider *)ram(address))
#define RACE_CAR_SPRAY(address) ((struct race_car_spray *)ram(address))
#define SPRAY_ANIMATION_NUMBERS(address) ((const uint16_t *)data_at(address))
#define WHEEL_EFFECT_VALUES(address) ((uint8_t *)ram(address))
#define SPRITE_WORDS(address) ((uint16_t *)board(address))
#define SPRITE_ENTRY(address) ((struct sprite_entry *)board(address))
#define PREVIOUS_SPRITE_WORDS(address) ((uint16_t *)board(address))
#define RACE_ORDER_PLAYERS(address) ((uint8_t *)ram(address))
#define OBJECT_TEXT_CHARACTERS(address) ((uint8_t *)ram(address))
#define CHECKPOINT_COUNTS(address) ((uint8_t *)ram(address))
#define TORQUE_CURVE_FORCES(address) ((uint16_t *)ram(address))
#define BOOKKEEPING_HALFWORDS(address) ((uint16_t *)board(address))
#define BOOKKEEPING_WORDS(address) ((const uint16_t *)data_at(address))
#define SEAT_SOUND_COUNTS(address) ((uint8_t *)ram(address))
#define CHUTE_UNIT_SETTINGS(address) ((uint8_t *)ram(address))
#define METER_PULSES(address) ((uint8_t *)ram(address))
#define ANALOG_VALUES(address) ((uint8_t *)ram(address))
#define ANALOG_CALIBRATION_BYTES(address) ((uint8_t *)ram(address))
#define LCD_CHARACTERS(address) ((uint8_t *)ram(address))
#define SETTINGS_WORDS(address) ((uint16_t *)ram(address))
#define SPRITE_CLIP_COMMAND(address) ((struct sprite_clip_command *)ram(address))
#define TIME_TEXT(address) ((struct time_text *)ram(address))
#define NAME_TEXT(address) ((struct name_text *)ram(address))
#define ROW_TIME(address) ((struct row_time *)ram(address))
#define TIME_DIGIT(address) ((struct time_digit *)ram(address))
#define TESTED_WORK_RAM_WORDS(address) ((uint32_t *)ram(address))
#define TESTED_BOARD_RAM_HALFWORDS(address) ((uint16_t *)board(address))
#define COPIED_WORDS(address) ((uint32_t *)ram(address))
#define TESTED_SOUND_RAM_BYTES(address) ((uint8_t *)board_byte(address))
#define TIME_DIFFICULTY_SECONDS(address) ((uint8_t *)ram(address))
#define SETTING_BYTES(address) ((uint8_t *)ram(address))
#define KEPT_COURSE_RECORD(address) ((struct kept_course_record *)ram(address))
#define VIDEO_RAM_WORDS(address) ((uint16_t *)board(address))

/* the program ROM's tables of records, by name: name[i].field */

/* the program's 48-byte signature text, whose crc16 signature_checksum gives to load_settings */
extern const void *signature_text_data;
#define signature_text ((const uint8_t *)(signature_text_data))
/* the bars of the unused bar picture, place and scales of each, ended by a negative place (bar_picture_start) */
extern const void *bar_picture_bars_data;
#define bar_picture_bars ((const struct bar_picture_bar *)(bar_picture_bars_data))
/* 32 steps of the attract mode's lamp show, one entry per screen in each, indexed by 2 * step + screen
   (attract_lamps_update) */
extern const void *attract_lamp_steps_data;
#define attract_lamp_steps ((const struct attract_lamp_step *)(attract_lamp_steps_data))
/* background set-up of the car presentation, one for each screen, indexed by screen index (car_presentation_update) */
extern const void *car_presentation_backgrounds_data;
#define car_presentation_backgrounds ((const struct background_setup *)(car_presentation_backgrounds_data))
/* the controls of the secret staff credits code in order, one control bit each, closed by 0
   (staff_credits_code_watch) */
extern const void *staff_credits_code_sequence_data;
#define staff_credits_code_sequence ((const uint8_t *)(staff_credits_code_sequence_data))
/* the staff credits texts, one record after another until a negative x (staff_credits_code_show) */
extern const void *staff_credits_texts_data;
#define staff_credits_texts ((const struct sprite_text_record *)(staff_credits_texts_data))
/* palettes the car name's letters cycle through, a negative entry looping back (step_palette) */
extern const void *car_name_letter_palette_steps_data;
#define car_name_letter_palette_steps ((const int16_t *)(car_name_letter_palette_steps_data))
/* by screen: where ranking_background_load writes the tilemap settings of the ranking's picture */
extern const void *ranking_background_register_sets_data;
#define ranking_background_register_sets ((const struct ranking_background_registers *)(ranking_background_register_sets_data))
/* the ten courses' default records, in course order, read by load_course_records */
extern const void *default_course_records_data;
#define default_course_records ((const struct course_record *)(default_course_records_data))
/* names not allowed, each four bytes (first letter lowest) as one number, closed by a negative entry;
   name_entry_finish makes them --- */
extern const void *name_entry_rejected_names_data;
#define name_entry_rejected_names ((const uint32_t *)(name_entry_rejected_names_data))
/* by screen: the background of the certificate screen, set up by name_entry_update */
extern const void *name_entry_backgrounds_data;
#define name_entry_backgrounds ((const struct background_setup *)(name_entry_backgrounds_data))
/* stage and car model of the demo race of each presented car, indexed by screen attract_car (game_mode_play) */
extern const void *attract_demo_races_data;
#define attract_demo_races ((const struct demo_race_choice *)(attract_demo_races_data))
/* title of the song Meaning of the Light, shown with the route map when the race did not reach the goal
   (game_mode_play) */
extern const void *meaning_of_the_light_title_data;
#define meaning_of_the_light_title ((const struct song_title_record *)(meaning_of_the_light_title_data))
/* by screen: where route_map_update writes the settings of the route map's two tilemaps */
extern const void *route_map_register_sets_data;
#define route_map_register_sets ((const struct route_map_registers *)(route_map_register_sets_data))
/* background of the route map, by screen * 2 + the first fork's direction */
extern const void *route_map_backgrounds_data;
#define route_map_backgrounds ((const struct background_setup *)(route_map_backgrounds_data))
/* places of the car on the leg from the start, by the leg's progress */
extern const void *route_map_start_leg_car_places_data;
#define route_map_start_leg_car_places ((const struct route_map_leg_car_place *)(route_map_start_leg_car_places_data))
/* places of the car on the leg from the first fork, by direction * 8 + progress */
extern const void *route_map_first_fork_leg_car_places_data;
#define route_map_first_fork_leg_car_places ((const struct route_map_leg_car_place *)(route_map_first_fork_leg_car_places_data))
/* places of the car on legs 2-5, by first direction * 24 + the leg's branch * 12 + progress, the same for every fork */
extern const void *route_map_fork_leg_car_places_data;
#define route_map_fork_leg_car_places ((const struct route_map_leg_car_place *)(route_map_fork_leg_car_places_data))
/* label of each row of the stage results, by stage: PRESTG, STAGE1-4, RESULT */
extern const void *stage_result_labels_data;
#define stage_result_labels ((const struct stage_result_text *)(stage_result_labels_data))
/* text of each place at a stage, 1st to 8th, by place 0-7 */
extern const void *stage_result_places_data;
#define stage_result_places ((const struct stage_result_place_text *)(stage_result_places_data))
/* the Retire text of the line where a race ended short of the goal */
extern const void *stage_result_retire_data;
#define stage_result_retire ((const struct stage_result_text *)(stage_result_retire_data))
/* the pictures of the close-up route map, 32 for each first direction, by direction * 32 + picture */
extern const void *route_map_landmarks_data;
#define route_map_landmarks ((const struct route_map_landmark_record *)(route_map_landmarks_data))
/* the thanks for playing that route_map_update scrolls on the LCD while nothing else scrolls there */
extern const void *thank_you_lcd_text_data;
#define thank_you_lcd_text ((const uint8_t *)(thank_you_lcd_text_data))
/* steps of the path of the cars on the road behind the certificate and the entry countdown, closed by size 0 */
extern const void *traffic_path_data;
#define traffic_path ((const struct traffic_path_step *)(traffic_path_data))
/* the car select's tile layer setup of each screen, by screen index */
extern const void *car_select_tilemap_setups_data;
#define car_select_tilemap_setups ((const struct car_select_tilemap_setup *)(car_select_tilemap_setups_data))
/* background of the entry countdown for each screen, by screen index */
extern const void *entry_countdown_backgrounds_data;
#define entry_countdown_backgrounds ((const struct background_setup *)(entry_countdown_backgrounds_data))
/* animation and palette of the eight cars, by car model: the turntable, the entry countdown's ring and its traffic */
extern const void *turntable_car_looks_data;
#define turntable_car_looks ((const struct animation_palette *)(turntable_car_looks_data))
/* the twelve groups of scenery round the car select's turntable, by the object's group */
extern const void *turntable_scenery_groups_data;
#define turntable_scenery_groups ((const struct turntable_scenery_group *)(turntable_scenery_groups_data))
/* screen x and frame of each of the eight letters of WELCOME!, by letter index */
extern const void *welcome_letter_places_data;
#define welcome_letter_places ((const struct welcome_letter_place *)(welcome_letter_places_data))
/* palettes the letters of WELCOME! cycle through with step_palette; a negative entry loops back */
extern const void *welcome_letter_palette_steps_data;
#define welcome_letter_palette_steps ((const int16_t *)(welcome_letter_palette_steps_data))
/* the pieces of the instructions under To Select A Car, closed by one with animation 0 */
extern const void *select_instruction_pieces_data;
#define select_instruction_pieces ((const struct select_instruction_piece *)(select_instruction_pieces_data))
/* palettes the picked transmission panel cycles through with step_palette; a negative entry loops back */
extern const void *transmission_panel_palette_steps_data;
#define transmission_panel_palette_steps ((const int16_t *)(transmission_panel_palette_steps_data))
/* animation and palette of the couple who drive each car model; read by driver_couple_start */
extern const void *driver_couple_looks_data;
#define driver_couple_looks ((const struct animation_palette *)(driver_couple_looks_data))
/* song title Mega Driver, started by car_select_run with the car select's music */
extern const void *mega_driver_title_data;
#define mega_driver_title ((const struct song_title_record *)(mega_driver_title_data))
/* the RIVAL SEKKIN !! text record, drawn by rival_warning_update */
extern const void *rival_warning_text_data;
#define rival_warning_text ((const struct sprite_text_record *)(rival_warning_text_data))
/* by stage: its two lists of roadside surfaces, taken by player_car_next_surfaces */
extern const void *stage_roadside_surface_lists_data;
#define stage_roadside_surface_lists ((const struct stage_roadside_surfaces *)(stage_roadside_surface_lists_data))
/* CHECK POINT text with arrows that branch_arrow_update scrolls on the LCD when the car took the left branch */
extern const void *check_point_lcd_text_branch_0_data;
#define check_point_lcd_text_branch_0 ((const uint8_t *)(check_point_lcd_text_branch_0_data))
/* CHECK POINT text with arrows that branch_arrow_update scrolls on the LCD when the car took the right branch */
extern const void *check_point_lcd_text_branch_1_data;
#define check_point_lcd_text_branch_1 ((const uint8_t *)(check_point_lcd_text_branch_1_data))
/* screen place of the small car image in each row of the checkpoint board, indexed by row */
extern const void *checkpoint_board_car_places_data;
#define checkpoint_board_car_places ((const struct checkpoint_board_place *)(checkpoint_board_car_places_data))
/* screen place of the car number in each row of the checkpoint board, indexed by row */
extern const void *checkpoint_board_number_places_data;
#define checkpoint_board_number_places ((const struct checkpoint_board_place *)(checkpoint_board_number_places_data))
/* screen place of the BEHIND label in each row of the checkpoint board, indexed by row; the first row has none */
extern const void *checkpoint_board_behind_places_data;
#define checkpoint_board_behind_places ((const struct checkpoint_board_place *)(checkpoint_board_behind_places_data))
/* screen place of the time text in each row of the checkpoint board, indexed by row */
extern const void *checkpoint_board_time_places_data;
#define checkpoint_board_time_places ((const struct checkpoint_board_place *)(checkpoint_board_time_places_data))
/* the TOTAL TIME label goal_update draws over the finish time */
extern const void *total_time_text_data;
#define total_time_text ((const struct sprite_text_record *)(total_time_text_data))
/* palettes of the fork arrow's colour cycle, one a frame; a negative entry steps back to the start of the list */
extern const void *branch_arrow_palette_steps_data;
#define branch_arrow_palette_steps ((const int16_t *)(branch_arrow_palette_steps_data))
/* title of the song Dream Flying, shown by goal_update after the finish */
extern const void *dream_flying_song_title_data;
#define dream_flying_song_title ((const struct song_title_record *)(dream_flying_song_title_data))
/* the NETWORK CHECK heading of the network check's result */
extern const void *network_check_text_data;
#define network_check_text ((const struct text_layer_record *)(network_check_text_data))
/* the COMMUNICATION SUCCESS line of the network check's result */
extern const void *communication_success_text_data;
#define communication_success_text ((const struct text_layer_record *)(communication_success_text_data))
/* the line of the network check that says this machine's ID; its number is written after it */
extern const void *machine_id_text_data;
#define machine_id_text ((const struct text_layer_record *)(machine_id_text_data))
/* the COMMUNICATION FAILED line of the network check's result */
extern const void *communication_failed_text_data;
#define communication_failed_text ((const struct text_layer_record *)(communication_failed_text_data))
/* the line saying this machine is stand alone, in the network check's result */
extern const void *stand_alone_machine_text_data;
#define stand_alone_machine_text ((const struct text_layer_record *)(stand_alone_machine_text_data))
/* the line saying this machine is the master controller, in the network check's result */
extern const void *master_machine_text_data;
#define master_machine_text ((const struct text_layer_record *)(master_machine_text_data))
/* the line saying this machine is a slave, in the network check's result */
extern const void *slave_machine_text_data;
#define slave_machine_text ((const struct text_layer_record *)(slave_machine_text_data))
/* the line saying this machine is in ISDN mode, in the network check's result */
extern const void *isdn_machine_text_data;
#define isdn_machine_text ((const struct text_layer_record *)(isdn_machine_text_data))
/* heading of the network check on a machine set as link master */
extern const void *network_check_master_text_data;
#define network_check_master_text ((const struct text_layer_record *)(network_check_master_text_data))
/* heading of the network check on a machine not set as link master */
extern const void *network_check_slave_text_data;
#define network_check_slave_text ((const struct text_layer_record *)(network_check_slave_text_data))
/* heading of the network check in ISDN mode */
extern const void *network_check_isdn_text_data;
#define network_check_isdn_text ((const struct text_layer_record *)(network_check_isdn_text_data))
/* the BOARD CHECK line shown before the link board is tested */
extern const void *board_check_text_data;
#define board_check_text ((const struct text_layer_record *)(board_check_text_data))
/* the WAIT line that blinks while the network check waits for the link board */
extern const void *wait_text_data;
#define wait_text ((const struct text_layer_record *)(wait_text_data))
/* the CHECK NETWORK STATUS line that blinks while network_check waits for the link board's flag */
extern const void *check_network_status_text_data;
#define check_network_status_text ((const struct text_layer_record *)(check_network_status_text_data))
/* the CHECK TRANS END line shown while network_check waits for the first transfer to end */
extern const void *check_trans_end_text_data;
#define check_trans_end_text ((const struct text_layer_record *)(check_trans_end_text_data))
/* the NETWORK ERROR line that blinks once the network check has halted */
extern const void *network_error_text_data;
#define network_error_text ((const struct text_layer_record *)(network_error_text_data))
/* the CONNECTION ERROR text list, shown when the link board's memory or greeting test fails */
extern const void *connection_error_texts_data;
#define connection_error_texts ((const struct text_layer_record *)(connection_error_texts_data))
/* the COMMUNICATION BOARD ERROR text list, shown when the link board's self test fails */
extern const void *communication_board_error_texts_data;
#define communication_board_error_texts ((const struct text_layer_record *)(communication_board_error_texts_data))
/* the COMMUNICATION TIME OUT text list, shown when the link board never answers (network_check_wait_board) */
extern const void *communication_time_out_texts_data;
#define communication_time_out_texts ((const struct text_layer_record *)(communication_time_out_texts_data))
/* records for ending a sprite list, indexed by the screen and sprite_list_buffers; read by finish_sprite_list */
extern const void *sprite_list_switches_data;
#define sprite_list_switches ((const struct sprite_list_switch *const *)sprite_list_switches_data)
/* eight sprite list switches, one per screen and buffer state, read through sprite_list_switches when a screen's
   sprite list is finished */
extern const void *sprite_list_switch_records_data;
#define sprite_list_switch_records ((const struct sprite_list_switch *)(sprite_list_switch_records_data))
/* by screen index, the two tile layers init_mixer turns off on that screen */
extern const void *hidden_layer_pairs_data;
#define hidden_layer_pairs ((const struct hidden_layer_pair *)(hidden_layer_pairs_data))
/* by screen index, the hardware of each screen, read by init_screen */
extern const void *screen_hardware_records_data;
#define screen_hardware_records ((const struct screen_hardware *const *)screen_hardware_records_data)
/* one record: the race view's draw distances by number of racers, eye distance, sprite origin and view pitch base by
   car model */
extern const void *screen_view_defaults_data;
#define screen_view_defaults ((const struct screen_view_default *)(screen_view_defaults_data))
/* the reset values of the bookkeeping's counters, which bookkeeping_reset copies over the block and then into its
   backup */
extern const void *bookkeeping_defaults_data;
#define bookkeeping_defaults ((const uint16_t *)(bookkeeping_defaults_data))
/* the record of seat 1's first coin chute, passed by update_coins to insert_coin */
extern const void *seat1_first_chute_entry_data;
#define seat1_first_chute_entry ((const struct coin_chute *)(seat1_first_chute_entry_data))
/* the record of seat 1's second coin chute, passed by update_coins to insert_coin */
extern const void *seat1_second_chute_entry_data;
#define seat1_second_chute_entry ((const struct coin_chute *)(seat1_second_chute_entry_data))
/* the record of seat 2's first coin chute, passed by update_coins to insert_coin */
extern const void *seat2_first_chute_entry_data;
#define seat2_first_chute_entry ((const struct coin_chute *)(seat2_first_chute_entry_data))
/* the record of seat 2's second coin chute, passed by update_coins to insert_coin */
extern const void *seat2_second_chute_entry_data;
#define seat2_second_chute_entry ((const struct coin_chute *)(seat2_second_chute_entry_data))
/* the screen_fade_start of each kind of screen fade, by fade_kind; step_screen_fade reads the first, to black, by
   this name */
extern const void *screen_fade_starts_data;
#define screen_fade_starts ((const struct screen_fade_start *)(screen_fade_starts_data))
/* the screen_fade_start of fade_kind 1, from black, read by step_screen_fade */
extern const void *screen_fade_from_black_data;
#define screen_fade_from_black ((const struct screen_fade_start *)(screen_fade_from_black_data))
/* the screen_fade_start of fade_kind 2, to white, read by step_screen_fade */
extern const void *screen_fade_to_white_data;
#define screen_fade_to_white ((const struct screen_fade_start *)(screen_fade_to_white_data))
/* the screen_fade_start of fade_kind 3, from white, read by step_screen_fade */
extern const void *screen_fade_from_white_data;
#define screen_fade_from_white ((const struct screen_fade_start *)(screen_fade_from_white_data))
/* the screen_fade_start of fade_kind 4, to a red tint, read by step_screen_fade */
extern const void *screen_fade_to_red_tint_data;
#define screen_fade_to_red_tint ((const struct screen_fade_start *)(screen_fade_to_red_tint_data))
/* the screen_fade_start of fade_kind 5, back from the red tint, read by step_screen_fade */
extern const void *screen_fade_from_red_tint_data;
#define screen_fade_from_red_tint ((const struct screen_fade_start *)(screen_fade_from_red_tint_data))
/* by car model: the car's box, added to its place by player_car_write_hit_box */
extern const void *car_hit_box_sizes_data;
#define car_hit_box_sizes ((const struct item_hit_box *)(car_hit_box_sizes_data))
/* sounds of the race's opening, each with the count at which it plays */
extern const void *race_opening_sound_cues_data;
#define race_opening_sound_cues ((const struct sound_cue *)(race_opening_sound_cues_data))
/* sounds played as a stage's end nears, each after its delay; read by stage_end_sounds_update */
extern const void *stage_end_sound_cues_data;
#define stage_end_sound_cues ((const struct sound_cue *)(stage_end_sound_cues_data))
/* actors (handler and script) race_car_start_ending starts when the screen's car did not finish the race */
extern const void *unfinished_ending_actors_data;
#define unfinished_ending_actors ((const struct object_list_pair *)(unfinished_ending_actors_data))
/* by screen: the road layer's setup, read by road_surface_start */
extern const void *road_surface_layer_setups_data;
#define road_surface_layer_setups ((const struct road_surface_layer_setup *)(road_surface_layer_setups_data))
/* page numbers and page_table bytes of the first flag's road_tiles_change: by road page set and by screen, and the
   table's bytes after each change */
extern const void *road_tiles_change_first_data_data;
#define road_tiles_change_first_data ((const uint8_t *)(road_tiles_change_first_data_data))
/* page numbers and page_table bytes of the second flag's road_tiles_change: by road page set and by screen, and the
   table's bytes after each change */
extern const void *road_tiles_change_second_data_data;
#define road_tiles_change_second_data ((const uint8_t *)(road_tiles_change_second_data_data))
/* by screen: the background layer's setup, read by race_background_update */
extern const void *race_background_layer_setups_data;
#define race_background_layer_setups ((const struct race_background_layer_setup *)(race_background_layer_setups_data))
/* page words of the race's background, in sets of four picked by page_half times 2 plus the branch; a change writes
   a set one word at a time */
extern const void *background_page_words_data;
#define background_page_words ((const uint32_t *)(background_page_words_data))
/* pixel rows of the LCDs' eight custom characters, the DJ's face among them, closed by a negative byte; sent by
   lcd_start */
extern const void *lcd_custom_characters_data;
#define lcd_custom_characters ((const uint8_t *)(lcd_custom_characters_data))
/* the LCD line shown at start-up and after the test mode, SEGA Enterprises */
extern const void *lcd_boot_text_data;
#define lcd_boot_text ((const struct lcd_text_line *)(lcd_boot_text_data))
/* the eleven songs of the radio, ten to step through and Jingle Bell: sound and title, indexed by song number
   (car_radio_song) */
extern const void *radio_songs_data;
#define radio_songs ((const struct radio_song *)(radio_songs_data))
/* title shown when the radio goes to the station, Mega Radio Station (car_radio_update) */
extern const void *radio_station_title_data;
#define radio_station_title ((const struct song_title_record *)(radio_station_title_data))
/* the DJ's messages, voice and mouth shapes of each, indexed by message number (start_dj_message) */
extern const void *dj_messages_data;
#define dj_messages ((const struct dj_message *)(dj_messages_data))
/* the two pictures of the turn the ignition key prompt, the words and the key, indexed by piece
   (ignition_key_prompt_update) */
extern const void *ignition_key_prompt_pieces_data;
#define ignition_key_prompt_pieces ((const struct picture_record *)(ignition_key_prompt_pieces_data))
/* the text FREE PLAY of the credits line (credit_display_update) */
extern const void *credit_free_play_text_data;
#define credit_free_play_text ((const struct sprite_text_record *)(credit_free_play_text_data))
/* the word Credit of the credits line, used with 0 or 1 credits (credit_display_update) */
extern const void *credit_singular_text_data;
#define credit_singular_text ((const struct sprite_text_record *)(credit_singular_text_data))
/* the word Credits of the credits line, used with 2 or more (credit_display_update) */
extern const void *credit_plural_text_data;
#define credit_plural_text ((const struct sprite_text_record *)(credit_plural_text_data))
/* the eight cars driving past at the bottom of the title, indexed by title_car index (title_car_drive) */
extern const void *title_car_records_data;
#define title_car_records ((const struct title_car_record *)(title_car_records_data))
/* palettes the title logo flashes through after sliding in, one a frame (title_logo_update) */
extern const void *title_logo_flash_palettes_data;
#define title_logo_flash_palettes ((const uint16_t *)(title_logo_flash_palettes_data))
/* palettes the cyan copy of the logo flashes through before it ends, one a frame (title_logo_copy_update) */
extern const void *title_logo_copy_flash_palettes_data;
#define title_logo_copy_flash_palettes ((const uint16_t *)(title_logo_copy_flash_palettes_data))
/* still pictures of the title, indexed by title_picture index: copyright, board behind the logo, SEGA logo
   (title_picture_draw) */
extern const void *title_pictures_data;
#define title_pictures ((const struct picture_record *)(title_pictures_data))
/* where each of the two seagulls starts, indexed by its index (title_seagull_fly) */
extern const void *title_seagull_places_data;
#define title_seagull_places ((const struct title_place *)(title_seagull_places_data))
/* where each of the three lines across the logo starts, off the left edge, indexed by its index
   (title_logo_stripe_update) */
extern const void *title_logo_stripe_places_data;
#define title_logo_stripe_places ((const struct title_place *)(title_logo_stripe_places_data))
/* where each of the three logo cars starts, on the lines across the logo, indexed by its index
   (title_logo_car_update) */
extern const void *title_logo_car_places_data;
#define title_logo_car_places ((const struct title_place *)(title_logo_car_places_data))
/* frames after the logo appears at which three more logo cars start, closed by 0 (title_screen_update) */
extern const void *title_logo_car_wave_frames_data;
#define title_logo_car_wave_frames ((const uint16_t *)(title_logo_car_wave_frames_data))
/* where each screen's two tilemaps are set, indexed by screen index (title_screen_update) */
extern const void *title_screen_layer_setups_data;
#define title_screen_layer_setups ((const struct title_screen_layer_setup *)(title_screen_layer_setups_data))
/* background set-up of the title, one for each screen, indexed by screen index (title_screen_update) */
extern const void *title_background_setups_data;
#define title_background_setups ((const struct background_setup *)(title_background_setups_data))
/* pictures of the captions over the demo race, indexed by demo_caption record (demo_caption_update) */
extern const void *demo_caption_pictures_data;
#define demo_caption_pictures ((const struct picture_record *)(demo_caption_pictures_data))
/* frame and routine of each group of captions over the demo race, closed by a last frame beyond them
   (demo_captions_run) */
extern const void *timeline_1AFC0_data;
#define timeline_1AFC0 ((const struct demo_caption_cue *)(timeline_1AFC0_data))
/* the text of the test mode menu: the title and its twelve items */
extern const void *test_mode_menu_text_data;
#define test_mode_menu_text ((const struct test_mode_text_line *)(test_mode_menu_text_data))
/* the E2PROM WRITE COUNT label, shown on the menu while SERVICE is held */
extern const void *test_mode_write_count_text_data;
#define test_mode_write_count_text ((const struct test_mode_text_line *)(test_mode_write_count_text_data))
/* the memory test page: the title, the chips' names and NOW TESTING */
extern const void *memory_test_page_text_data;
#define memory_test_page_text ((const struct test_mode_text_line *)(memory_test_page_text_data))
/* cell of each chip's result on the memory test page, 4 program chips then 21 memory chips */
extern const void *memory_test_result_cells_data;
#define memory_test_result_cells ((struct text_cell *const *)memory_test_result_cells_data)
/* the word for each memory test result, indexed by the result (0-3) */
extern const void *memory_test_result_texts_data;
#define memory_test_result_texts ((const struct memory_test_result_text *)(memory_test_result_texts_data))
/* the volume adjustment page's title, ADJUST and CANCEL */
extern const void *volume_adjustment_page_text_data;
#define volume_adjustment_page_text ((const struct test_mode_text_line *)(volume_adjustment_page_text_data))
/* the names of both monitors' wheel, accelerator and brake on the volume adjustment page */
extern const void *volume_adjustment_controls_text_data;
#define volume_adjustment_controls_text ((const struct test_mode_text_line *)(volume_adjustment_controls_text_data))
/* the ADJUSTING heading shown while the controls are calibrated */
extern const void *volume_adjusting_text_data;
#define volume_adjusting_text ((const struct test_mode_text_line *)(volume_adjusting_text_data))
/* first cell of each of the six controls' bars on the volume adjustment page */
extern const void *volume_adjustment_bar_cells_data;
#define volume_adjustment_bar_cells ((struct text_cell *const *)volume_adjustment_bar_cells_data)
/* the six empty bars, redrawn each frame by test_mode_volume_adjustment_draw */
extern const void *volume_adjustment_bars_text_data;
#define volume_adjustment_bars_text ((const struct test_mode_text_line *)(volume_adjustment_bars_text_data))
/* the input test's title, monitor headings and input names */
extern const void *input_test_page_text_data;
#define input_test_page_text ((const struct test_mode_text_line *)(input_test_page_text_data))
/* the input test's empty bars and names, redrawn each frame */
extern const void *input_test_bars_text_data;
#define input_test_bars_text ((const struct test_mode_text_line *)(input_test_bars_text_data))
/* cell of the hexadecimal value of each control: monitor A's three, then monitor B's */
extern const void *input_test_number_cells_data;
#define input_test_number_cells ((struct text_cell *const *)input_test_number_cells_data)
/* the switches the input test shows, on both monitors, ended by an entry whose bit is 128 or more */
extern const void *input_test_switches_data;
#define input_test_switches ((const struct input_test_switch *)(input_test_switches_data))
/* cells of the On/Off of SERVICE on monitor A, SERVICE on monitor B and TEST */
extern const void *input_test_service_test_cells_data;
#define input_test_service_test_cells ((struct text_cell *const *)input_test_service_test_cells_data)
/* the On (0) and Off (1) cell pairs, indexed by the switch's input bit */
extern const void *input_test_on_off_cells_data;
#define input_test_on_off_cells ((const struct text_cell_pair *)(input_test_on_off_cells_data))
/* first cell of each control's 16-cell bar on the input test */
extern const void *input_test_bar_cells_data;
#define input_test_bar_cells ((struct text_cell *const *)input_test_bar_cells_data)
/* the output test's title and the ten output names */
extern const void *output_test_page_text_data;
#define output_test_page_text ((const struct test_mode_text_line *)(output_test_page_text_data))
/* the ten outputs the output test shows and toggles, monitor A's and monitor B's */
extern const void *output_test_outputs_data;
#define output_test_outputs ((const struct output_test_output *)(output_test_outputs_data))
/* the Off (0) and On (1) cell pairs, indexed by the output's bit */
extern const void *output_test_on_off_cells_data;
#define output_test_on_off_cells ((const struct text_cell_pair *)(output_test_on_off_cells_data))
/* the sound test's title, the monitor number lines and EXIT */
extern const void *sound_test_page_text_data;
#define sound_test_page_text ((const struct test_mode_text_line *)(sound_test_page_text_data))
/* the heading C.R.T. TEST 1/2 */
extern const void *crt_test_first_page_text_data;
#define crt_test_first_page_text ((const struct test_mode_text_line *)(crt_test_first_page_text_data))
/* the heading C.R.T. TEST 2/2 */
extern const void *crt_test_second_page_text_data;
#define crt_test_second_page_text ((const struct test_mode_text_line *)(crt_test_second_page_text_data))
/* the game assignments' title and item names */
extern const void *game_assignments_page_text_data;
#define game_assignments_page_text ((const struct test_mode_text_line *)(game_assignments_page_text_data))
/* the coin assignments' title, COIN/CREDIT SETTING, MANUAL SETTING and EXIT */
extern const void *coin_assignments_page_text_data;
#define coin_assignments_page_text ((const struct test_mode_text_line *)(coin_assignments_page_text_data))
/* the manual coin setting page's text */
extern const void *coin_manual_page_text_data;
#define coin_manual_page_text ((const struct test_mode_text_line *)(coin_manual_page_text_data))
/* the fixed characters of a coin and credit line, after its first cell, closed by 0; the counts are drawn over it */
extern const void *coin_assignments_line_text_data;
#define coin_assignments_line_text ((const uint8_t *)(coin_assignments_line_text_data))
/* the NO BONUS ADDER line of the manual coin setting, when bonus_adder is 0 */
extern const void *no_bonus_adder_text_data;
#define no_bonus_adder_text ((const struct test_mode_text_line *)(no_bonus_adder_text_data))
/* the FREE PLAY line of the manual coin setting, when bonus_adder is negative */
extern const void *bonus_free_play_text_data;
#define bonus_free_play_text ((const struct test_mode_text_line *)(bonus_free_play_text_data))
/* the words after the bonus adder's digit: the coins that give one extra coin */
extern const void *bonus_adder_text_data;
#define bonus_adder_text ((const struct test_mode_text_line *)(bonus_adder_text_data))
/* the 26 coin/credit presets, indexed by coin_setting */
extern const void *coin_setting_records_data;
#define coin_setting_records ((const struct coin_setting_record *)(coin_setting_records_data))
/* the network assignments' title and item names */
extern const void *network_assignments_page_text_data;
#define network_assignments_page_text ((const struct test_mode_text_line *)(network_assignments_page_text_data))
/* the link settings for each privilege mode (slave, master; a third entry is never selected) */
extern const void *privilege_mode_settings_data;
#define privilege_mode_settings ((const struct privilege_mode_setting *)(privilege_mode_settings_data))
/* the digits of a record time in hundredths, largest first, ended by a negative divisor */
extern const void *time_digit_steps_data;
#define time_digit_steps ((const struct time_digit_step *)(time_digit_steps_data))
/* the first bookkeeping page's title and labels */
extern const void *bookkeeping_first_page_text_data;
#define bookkeeping_first_page_text ((const struct test_mode_text_line *)(bookkeeping_first_page_text_data))
/* the second bookkeeping page's title and labels: the time histogram and the course records */
extern const void *bookkeeping_second_page_text_data;
#define bookkeeping_second_page_text ((const struct test_mode_text_line *)(bookkeeping_second_page_text_data))
/* six-character colour name of each of the eight cars, indexed by the car of a course record */
extern const void *car_colour_names_data;
#define car_colour_names ((const uint8_t *)(car_colour_names_data))
/* the backup data clear page: title, YES and NO */
extern const void *backup_data_clear_page_text_data;
#define backup_data_clear_page_text ((const struct test_mode_text_line *)(backup_data_clear_page_text_data))
/* the COMPLETED message after the backup data is cleared */
extern const void *backup_data_clear_completed_text_data;
#define backup_data_clear_completed_text ((const struct test_mode_text_line *)(backup_data_clear_completed_text_data))
/* the caution shown when the EEPROM has been written 10,000 times */
extern const void *eeprom_caution_text_data;
#define eeprom_caution_text ((const struct test_mode_text_line *)(eeprom_caution_text_data))
/* the line SELECT BY SERVICE BUTTON AND PUSH TEST BUTTON at the bottom of the test pages */
extern const void *test_mode_instructions_text_data;
#define test_mode_instructions_text ((const struct test_mode_text_line *)(test_mode_instructions_text_data))
/* the blinking prompt PUSH TEST BUTTON TO EXIT */
extern const void *exit_prompt_text_data;
#define exit_prompt_text ((const struct test_mode_text_line *)(exit_prompt_text_data))
/* the blinking prompt PUSH TEST BUTTON TO CONTINUE */
extern const void *continue_prompt_text_data;
#define continue_prompt_text ((const struct test_mode_text_line *)(continue_prompt_text_data))
/* block of 256 colours copied into the screen's palette at boot by upload_boot_palettes */
extern const void *boot_palette_9e00_data;
#define boot_palette_9e00 ((const struct palette_block *)(boot_palette_9e00_data))
/* palette block of 16 black colours queued by the ISDN screen, the car presentation and the boot palettes */
extern const void *black_background_palette_data;
#define black_background_palette ((const struct palette_block *)(black_background_palette_data))
/* colour words of each palette, indexed by object.palette: a sprite's piece takes the word of its own number */
extern const void *sprite_palettes_data;
#define sprite_palettes ((const uint16_t *const *)sprite_palettes_data)
/* every sprite animation, indexed by object.animation */
extern const void *sprite_animations_data;
#define sprite_animations ((const struct sprite_animation *const *)sprite_animations_data)
/* entry 116 of the table of animations, the road piece of the branch not taken; fork_branch_sprite reads its first
   frame */
extern const void *fork_branch_piece_animation_data;
#define fork_branch_piece_animation ((const struct sprite_animation *const *)fork_branch_piece_animation_data)
/* by stage: the start of its course_entry stream; read by player_car_start_course and init_screen */
extern const void *stage_courses_data;
#define stage_courses ((const struct course_entry *const *)stage_courses_data)
/* empty sprite places: last frame's for a road row not drawn before; its first words clear the place after a row's
   last item */
extern const void *blank_sprite_places_data;
#define blank_sprite_places ((const uint16_t *)(blank_sprite_places_data))
/* the first list of packed tile pages that initialise_devices unpacks at boot */
extern const void *boot_tile_pages_5d_data;
#define boot_tile_pages_5d ((const struct tile_page_entry *)(boot_tile_pages_5d_data))
/* the second list of packed tile pages that initialise_devices unpacks at boot */
extern const void *boot_tile_pages_5e_data;
#define boot_tile_pages_5e ((const struct tile_page_entry *)(boot_tile_pages_5e_data))
/* the third list of packed tile pages that initialise_devices unpacks at boot, holding several pages */
extern const void *boot_tile_pages_29_to_4e_data;
#define boot_tile_pages_29_to_4e ((const struct tile_page_entry *)(boot_tile_pages_29_to_4e_data))
/* the four tile pages race_background_update loads at the start when there is no background, as in stage 0 */
extern const void *no_background_tile_pages_data;
#define no_background_tile_pages ((const struct tile_page_entry *)(no_background_tile_pages_data))
/* the sizes of all sprite pieces, indexed by a piece's sprite number over 3 plus the object's size_step */
extern const void *sprite_size_steps_data;
#define sprite_size_steps ((const struct sprite_size_step *)(sprite_size_steps_data))
/* palette fades entry_countdown_start starts when the entry countdown's screen is set up */
extern const void *entry_countdown_palette_fades_data;
#define entry_countdown_palette_fades ((const struct palette_fade_list *)(entry_countdown_palette_fades_data))
/* palette fades of the certificate screen, started by name_entry_update */
extern const void *name_entry_palette_fades_data;
#define name_entry_palette_fades ((const struct palette_fade_list *)(name_entry_palette_fades_data))
/* palette list queued when the wheel picks manual */
extern const void *manual_picked_palettes_data;
#define manual_picked_palettes ((const struct palette_block_list *)(manual_picked_palettes_data))
/* palette list queued when the wheel picks automatic */
extern const void *automatic_picked_palettes_data;
#define automatic_picked_palettes ((const struct palette_block_list *)(automatic_picked_palettes_data))
/* the colour block list race_background_update queues at the start when there is no background */
extern const void *no_background_palettes_data;
#define no_background_palettes ((const struct palette_block_list *)(no_background_palettes_data))
/* block of 2560 colours copied into the screen's palette at boot by upload_boot_palettes */
extern const void *boot_palette_8000_data;
#define boot_palette_8000 ((const struct palette_block *)(boot_palette_8000_data))
/* size step of a road row's item by distance: one list for each size_table, indexed by the item's shifted scale over
   32 (0-127) */
extern const void *road_row_size_step_lists_data;
#define road_row_size_step_lists ((const uint8_t *const *)road_row_size_step_lists_data)
/* shift of a road row's item size by distance: one list for each size_table, indexed as road_row_size_step_lists */
extern const void *road_row_size_shift_lists_data;
#define road_row_size_shift_lists ((const int8_t *const *)road_row_size_shift_lists_data)

/* a record of the program ROM's that is a structure of the state's, by name */

/* the settings block of the program's data, with its mark and both copies, that load_settings puts over a bad one */
extern const void *default_settings_data;
#define default_settings (*(const struct eeprom_contents *)default_settings_data)

/* The game's state: the work RAM (128 KB at 200000 on the board), laid out as the original had it,
   so that each frame's state compares byte for byte with the original's. The code reaches it
   through game: game->game_frame_count; the runtime keeps one (runtime/src/game.c). The stacks are
   the V70's, which the decompiled program does not use */
#pragma pack(push, 1)
/* the game's own variables, in the original's layout: both screens with their objects, coins, inputs, settings, test
   mode, link and race records. pad_: stretches between the named variables that no name covers; they keep each
   member at its original place */
struct game
{
	struct object_area object_area_1;              /* screen 1's objects and their lists */
	struct screen screen_1;                        /* the first screen's state: its player's game mode, car, view,
	                                                  inputs and sound requests */
	uint32_t waiting_task_frame;                   /* the waiting task's stack frame in the original; the task swap
	                                                  keeps a mark of that task here, and boot clears from here on */
	uint32_t waiting_task_stack;                   /* in the original, the waiting task's stack pointer; nothing in
	                                                  the C gives it a value, it is only cleared */
	uint8_t pad_20E008[0x2];
	uint16_t vblanks_since_start;                  /* vertical blanks counted since the frame loops last started;
	                                                  nothing reads it */
	uint8_t pad_20E00C[0x2];
	uint8_t debug_timer_rounds;                    /* counted down every vertical blank; nothing in the C reads it */
	uint8_t pad_20E00F[0x11];
	uint16_t sprite_list_buffers;                  /* which of the sprite list buffers come next; finish_sprite_list
	                                                  picks its switch record by it and the screen */
	uint8_t sprite_lists_set_up;                   /* set to 1 by init_sprite_lists; nothing reads it */
	uint8_t frame_ready;                           /* set to 255 by the vertical blank; wait_for_frame waits for it
	                                                  and clears it */
	uint8_t single_task;                           /* not 0: one task runs both screens' frames in turn and the
	                                                  vertical blank does not swap tasks; nothing in the C sets it */
	uint8_t pad_20E025[0x1];
	uint8_t game_frame_count;                      /* frames run by screen 1's loop, wrapping at 256; the name entry
	                                                  blinks by it */
	uint8_t send_video_registers;                  /* not 0: the vertical blank sends all of video_registers, then
	                                                  clears it; set when a background or layer setup changes */
	uint8_t task_swapping;                         /* not 0: the vertical blank swaps the two screens' tasks; off for
	                                                  the test mode */
	uint8_t pad_20E029[0x2];
	uint8_t second_task_waiting;                   /* 255 while screen 1's frame sends the link records and waits;
	                                                  second_task_frames then leaves the link alone */
	uint8_t timer_interrupts_left;                 /* timer interrupts left in this video frame to feed the LCD, 34
	                                                  at each vertical blank */
	uint8_t vblank_counter;                        /* vertical blanks counted, wrapping at 256; attract_lamps_update
	                                                  steps the lamps by it */
	uint8_t cleared_on_race_over;                  /* cleared when a race being over sends a screen to the ranking;
	                                                  nothing reads it */
	uint8_t pad_20E02F[0x1];
	uint8_t car_numbers[0x8];                      /* each player's car number, indexed by player and taken from the
	                                                  link records; shown as 1-8 and used to pick number pictures */
	uint16_t link_wait_frames_start;               /* the value link_send_records puts into link_wait_frames off
	                                                  ISDN; nothing sets it, so it stays 0 */
	uint16_t total_time_count;                     /* the bookkeeping's total time in progress: gains 17 each
	                                                  vertical blank outside the test mode, a second at each 1000
	                                                  (2000 every 73rd) */
	uint8_t pad_20E03C[0x4];
	uint8_t machine_count;                         /* cabinets taking part: 1 alone, on ISDN half the players, 0
	                                                  before the network check counts them */
	uint8_t player_count;                          /* players of the race, 2 on a cabinet alone; bounds the loops
	                                                  over the players' race records */
	uint8_t link_off;                              /* 1 when the cabinet plays alone (set so, or no link): no race
	                                                  records go over the link */
	uint8_t link_failed;                           /* 0 the link is good; 1 it was lost; 255 the network check was
	                                                  given up or ended in an error */
	uint8_t pad_20E044[0x2];
	uint16_t link_wait_frames;                     /* frames left of the network check's waits for the link: 3600 for
	                                                  the link itself, then 60 more on ISDN */
	uint16_t network_check_blink_counter;          /* frames counted by network_check_blink_text, which flips its
	                                                  text every 16 */
	uint8_t isdn_players_this_side;                /* ISDN: players on this side of the line, set by
	                                                  isdn_count_players; nothing reads it */
	uint8_t isdn_players_other_side;               /* ISDN: players on the other side of the line, set by
	                                                  isdn_count_players; nothing reads it */
	uint8_t pad_20E04C[0x14];
	uint32_t link_wait_count;                      /* ISDN: link timer interrupts since the last message from the
	                                                  link; nothing reads it */
	uint8_t pad_20E064[0x1C];
	struct coin_meter coin_meters[4];              /* the coin meters' pulses: seat 1's first and second chute, then
	                                                  seat 2's */
	uint8_t seat1_coin_sounds;                     /* coin sounds still to play on screen 1, one each vertical blank */
	uint8_t seat2_coin_sounds;                     /* coin sounds still to play on screen 2, one each vertical blank */
	uint8_t seat1_service_sounds;                  /* set to 1 by a service credit of seat 1, until update_coins
	                                                  plays its sound */
	uint8_t seat2_service_sounds;                  /* set to 1 by a service credit of seat 2, until update_coins
	                                                  plays its sound */
	uint8_t pad_20E090[0x1];
	uint8_t chute_entry_offset;                    /* 0 the seats' two coin chutes are counted apart, 20 the second
	                                                  counts as the first; set by init_coins */
	uint8_t port_d_outputs[0x2];                   /* each seat's steady outputs: the coin meters (bits 0-1) and the
	                                                  START lamp (bit 2); update_lamps adds the other lamps and the
	                                                  wheel motor */
	uint8_t port_g_outputs[0x2];                   /* each seat's button lamps: bit 0 DJ/MUSIC, bit 1 the << >>
	                                                  buttons; sent along with the LCD's data */
	uint8_t pad_20E096[0xA];
	struct seat_credits seat_credits[2];           /* the coins and credits of seat 1 and seat 2 */
	uint8_t pad_20E0B0[0x10];
	struct lamp checkpoint_lamps[2];               /* each seat's CHECK POINT lamp, blinked by update_lamps */
	struct lamp leader_lamps[2];                   /* each seat's RACE LEADER lamp, blinked by update_lamps */
	uint8_t wheel_motor[0x2];                      /* each seat's wheel motor output bits, 0 off; set by crashes and
	                                                  off road, sent by update_lamps when STEERING WHEEL REACTION is
	                                                  on */
	uint8_t pad_20E0D2[0x2A];
	uint8_t screen_2_vblanks;                      /* vertical blanks counted for screen 2's task, wrapping at 256;
	                                                  nothing reads it */
	uint8_t screen_2_vblanks_high;                 /* cleared along with screen_2_vblanks; no carry reaches it and
	                                                  nothing reads it */
	uint8_t screen_1_vblanks;                      /* vertical blanks counted for screen 1's task, wrapping at 256;
	                                                  nothing reads it */
	uint8_t screen_1_vblanks_high;                 /* cleared along with screen_1_vblanks; no carry reaches it and
	                                                  nothing reads it */
	uint8_t switches;                              /* switches held now: bits 0-1 the seats' SERVICE, 2-3 seat 1's
	                                                  coin chutes, 4-5 seat 2's, bit 7 TEST */
	uint8_t previous_switches;                     /* the switches held at the reading before, same bits as switches */
	uint8_t switches_pressed;                      /* switches that went on at this reading, same bits as switches;
	                                                  read for SERVICE and TEST */
	uint8_t switches_released;                     /* switches let go at this reading, same bits as switches; a
	                                                  released coin switch counts its coin */
	uint8_t second_io_chip_port_f;                 /* four low bits of the second input chip's port F, inverted,
	                                                  taken by init_coins; nothing reads them */
	uint8_t pad_20E105[0xB];
	uint8_t analog_raw[0x6];                       /* the analog controls as converted, 0-255: seat 1's wheel,
	                                                  accelerator and brake, then seat 2's */
	uint8_t analog_inputs[0x6];                    /* the analog controls scaled to 0-255 between their calibrations,
	                                                  in the same order as analog_raw */
	uint8_t pad_20E11C[0x4];
	uint8_t seat_1_player;                         /* screen 1's player plus 1, stored beside its packed inputs;
	                                                  nothing reads it */
	struct seat_inputs seat_1_inputs;              /* seat 1's packed controls for the coming frame */
	uint8_t seat_2_player;                         /* screen 2's player plus 1, stored beside its packed inputs;
	                                                  nothing reads it */
	struct seat_inputs seat_2_inputs;              /* seat 2's packed controls for the coming frame */
	uint8_t pad_20E12A[0xD6];
	uint16_t video_registers[0x48];                /* the game's copy of the video settings, sent by the vertical
	                                                  blank: layer control, the tilemaps' scrolls and page selects */
	uint16_t scroll_targets[0x10];                 /* the scrolls wanted next for the four tilemaps, x then y, two
	                                                  halfwords each; vblank_update_scrolls moves the screen half-way
	                                                  and then there */
	uint8_t tile_banks[0x4];                       /* the tile bank, 0-3, of each of the four tilemaps (0 and 2
	                                                  screen 1's, 1 and 3 screen 2's), sent in the vertical blank */
	uint8_t pad_20E2B4[0x4C];
	struct kept_course_record course_records[10];  /* the record of each of the ten courses: car model, name and time */
	uint8_t pad_20E33C[0x84];
	uint8_t lcd_send_buffer_1[0x10];               /* the 16 characters being sent to screen 1's LCD, a copy of its
	                                                  lcd_text */
	uint8_t lcd_send_buffer_2[0x10];               /* the 16 characters being sent to screen 2's LCD, a copy of its
	                                                  lcd_text */
	uint8_t pad_20E3E0[0x10];
	uint16_t lcd_restart_frames;                   /* vertical blanks left until the LCDs are started again, a minute
	                                                  apart; a game mode writes 0 to restart them at once */
	uint8_t lcd_send_step;                         /* the next step of the LCD's sending: 0-1 the command, 2-33 the
	                                                  characters' halves, 34 idle */
	uint8_t lcd_busy;                              /* not 0 while the LCDs' output is being written; lcd_refresh
	                                                  waits its turn then */
	uint8_t lcd_init_step;                         /* steps left of the LCDs' start sequence, one each timer
	                                                  interrupt; 0 when not starting */
	uint8_t pad_20E3F5[0x20B];
	struct eeprom_contents eeprom;                 /* the settings block loaded from the settings memory and saved
	                                                  back to it */
	uint8_t pad_20E680[0x80];
	uint8_t test_mode_on;                          /* not 0 while the test mode is on; set by the TEST switch,
	                                                  cleared on leaving */
	uint8_t test_mode_flags;                       /* bit 0 the menu is in CONTINUE mode, bit 1 settings changed and
	                                                  to be saved, bit 2 which half of the analog controls is read */
	uint8_t test_mode_cursor;                      /* the menu's item under the cursor: 0 the heading, 1-12 the items */
	uint8_t test_mode_page_cursor;                 /* the line under the cursor on the test mode's current page,
	                                                  counted from 0 */
	uint32_t test_mode_routine;                    /* the function of the test mode's current step, called by
	                                                  test_mode_frame each frame */
	union
	{
		uint32_t test_mode_blink_address;  /* the text cell where the test mode's cursor blinks */
		uint32_t test_mode_prompt_text;    /* the text record of the prompt test_mode_blink_prompt blinks, in the
		                                      same place as test_mode_blink_address */
	};
	uint8_t test_mode_buttons;                     /* test mode buttons held now, from both seats together: bit 0
	                                                  SERVICE, bit 1 TEST */
	uint8_t test_mode_buttons_previous;            /* the test mode buttons held the frame before */
	uint8_t test_mode_buttons_pressed;             /* test mode buttons that went down this frame: SERVICE moves the
	                                                  cursor, TEST chooses */
	uint8_t test_mode_buttons_released;            /* test mode buttons let go this frame */
	uint8_t test_mode_analog_inputs[0x6];          /* the six analog controls as the test mode reads them, 0-255:
	                                                  wheel, accelerator and brake of monitor A, then of B */
	uint8_t memory_test_results[0x19];             /* the state of each of the memory test's 25 chips, which picks
	                                                  the text drawn beside its name (memory_test_result_texts) */
	int8_t test_mode_blink_timer;                  /* frames until the test mode's blinking cursor or prompt flips */
	uint8_t sound_test_number_a;                   /* monitor A's place in the sound test's list: the next entry of
	                                                  sound_test_codes to play */
	uint8_t sound_test_number_b;                   /* monitor B's place in the sound test's list: the next entry of
	                                                  sound_test_codes to play */
	uint8_t test_mode_sound_queue_write;           /* where the next test mode sound request goes in
	                                                  test_mode_sound_queue, 0-15 */
	uint8_t test_mode_sound_queue_read;            /* where the next test mode sound request is taken from, 0-15 */
	uint16_t test_mode_sound_queue[0x10];          /* the test mode's ring of sound requests; a high byte set sends
	                                                  it to screen 2; test_mode_send_sound sends one a frame */
	uint8_t test_mode_privilege_mode;              /* the PRIVILEGE MODE shown on the network settings page: 0 SLAVE,
	                                                  1 MASTER */
	uint8_t pad_20E755[0x13AB];
	struct race races[2];                          /* the race records of this cabinet's two players, which are sent
	                                                  over the link */
	union
	{
		struct race race_copies[8];  /* the race records of all eight players as every screen reads them, filled from
		                                the link or from races */
		struct
		{
			uint8_t pad_to_race_copy_window_segments[0x46];
			uint16_t race_copy_window_segments;  /* another name for the first race copy's state.window_segment, the
			                                        segment where that player's view starts */
		};
	};
	struct object_area object_area_2;              /* screen 2's objects and their lists */
	struct screen screen_2;                        /* the second screen's state: its player's game mode, car, view,
	                                                  inputs and sound requests */
	struct race isdn_races[8];                     /* ISDN: the eight race records as they come from the link, copied
	                                                  to race_copies each frame */
	uint8_t pad_21E400[0xC00];
	uint8_t stacks[0x1000];                        /* room of the original program's stacks; boot only clears it */
};
#pragma pack(pop)
_Static_assert(sizeof(struct game) == 0x20000, "struct game is the work RAM");
_Static_assert(offsetof(struct game, object_area_1) == 0x0, "object_area_1 at its place in the work RAM");
_Static_assert(offsetof(struct game, screen_1) == 0x8000, "screen_1 at its place in the work RAM");
_Static_assert(offsetof(struct game, coin_meters) == 0xE080, "coin_meters at its place in the work RAM");
_Static_assert(offsetof(struct game, eeprom) == 0xE600, "eeprom at its place in the work RAM");
_Static_assert(offsetof(struct game, races) == 0xFB00, "races at its place in the work RAM");
_Static_assert(offsetof(struct game, race_copies) == 0xFC00, "race_copies at its place in the work RAM");
_Static_assert(offsetof(struct game, object_area_2) == 0x10000, "object_area_2 at its place in the work RAM");
_Static_assert(offsetof(struct game, screen_2) == 0x18000, "screen_2 at its place in the work RAM");
_Static_assert(offsetof(struct game, isdn_races) == 0x1E000, "isdn_races at its place in the work RAM");
_Static_assert(offsetof(struct game, stacks) == 0x1F000, "stacks at its place in the work RAM");
_Static_assert(offsetof(struct game, checkpoint_lamps) == 0xE0C0, "checkpoint_lamps at its place in the work RAM");
_Static_assert(offsetof(struct game, leader_lamps) == 0xE0C8, "leader_lamps at its place in the work RAM");
_Static_assert(offsetof(struct game, seat_credits) == 0xE0A0, "seat_credits at its place in the work RAM");
_Static_assert(offsetof(struct game, seat_1_inputs) == 0xE121, "seat_1_inputs at its place in the work RAM");
_Static_assert(offsetof(struct game, seat_2_inputs) == 0xE126, "seat_2_inputs at its place in the work RAM");
_Static_assert(offsetof(struct game, course_records) == 0xE300, "course_records at its place in the work RAM");
extern struct game *game;  /* the game's variables: both screens' blocks and objects, the saved settings, the race
                              records and the shared state */

/* the struct object_area below a struct screen of the state's, 0x8000 bytes below it */
static inline struct object_area *object_area_of(const struct screen *screen)
{
	if (screen == &game->screen_1)
		return &game->object_area_1;
	if (screen == &game->screen_2)
		return &game->object_area_2;
	board_outside(address_of(screen));
}

/* the layers' memories the game draws and keeps into: the video layer's two (the tiles, the text and the video's
   registers; the sprites' list), the sound's and the link's, each a structure with its variables at their places;
   the runtime has them (runtime/src/layer_memories.c) */
enum link_ram_bytes {
	LINK_MACHINE_COUNT = 0x0,
	LINK_MACHINE_NUMBER = 0x1,
	LINK_MASTER = 0x2,
	LINK_RECORDS_SENT = 0x3,
	LINK_ENTRIES_CLOSED = 0x5,
	LINK_BOARD_ERROR = 0x6,
	LINK_SECOND_BUFFER = 0x7,
	LINK_MESSAGE_KIND = 0x8,
};

#pragma pack(push, 1)
/* the link board's memory of 2 KB, shared with the board that joins the cabinets; reached through link */
struct link_ram
{
	uint8_t bytes[0x800];  /* the board's bytes: status and control ones at the start (the LINK_ names), and the race
	                          records and ISDN inputs exchanged */
};
#pragma pack(pop)
_Static_assert(sizeof(struct link_ram) == 0x800, "struct link_ram is the board's memory");
_Static_assert(offsetof(struct link_ram, bytes) == 0x0, "bytes at its place in the board's memory");
extern struct link_ram *link;  /* the link board's memory: used by the network check, the race record exchange and
                                  the ISDN code */

enum shared_ram_bookkeeping {
	bookkeeping_stored_checksum = 0x0,
	bookkeeping_coin_credits = 0x1,
	bookkeeping_service_credits = 0x2,
	bookkeeping_chute_a_coins = 0x3,
	bookkeeping_chute_b_coins = 0x5,
	bookkeeping_total_time = 0x8,
	bookkeeping_total_time_high = 0x9,
	bookkeeping_games_a = 0xA,
	bookkeeping_games_b = 0xB,
	bookkeeping_play_time_a = 0xC,
	bookkeeping_play_time_a_high = 0xD,
	bookkeeping_play_time_b = 0xE,
	bookkeeping_play_time_b_high = 0xF,
	bookkeeping_longest_play = 0x10,
	bookkeeping_shortest_play = 0x11,
	bookkeeping_histogram = 0x12,
	bookkeeping_course_records = 0x19,
	bookkeeping_seat_1_credits = 0x3A,
	bookkeeping_seat_1_byte = 0x3B,
	bookkeeping_seat_2_credits = 0x3C,
	bookkeeping_seat_2_byte = 0x3D,
	bookkeeping_backup = 0x3F,
	bookkeeping_backup_course_records = 0x57,
	bookkeeping_backup_seat_1_credits = 0x78,
	bookkeeping_backup_seat_1_byte = 0x79,
	bookkeeping_backup_seat_2_credits = 0x7A,
	bookkeeping_backup_seat_2_byte = 0x7B,
};

#pragma pack(push, 1)
/* the memory shared with the sound side; the game keeps its bookkeeping there. pad_: the rest of the shared memory,
   which this structure does not name; the screens' sound requests there are reached through sound_screens */
struct shared_ram
{
	uint8_t pad_700000[0x700];
	uint8_t pad_screen_sound_pages[0x200];
	uint8_t pad_700900[0x1600];
	uint16_t bookkeeping[0x7D];  /* the operator's counters, the course records and the credits, with a checksum and
	                                a backup copy (indices bookkeeping_*) */
	uint8_t pad_701FFA[0x5];
	uint8_t pad_sound_program_hold;
};
#pragma pack(pop)
_Static_assert(sizeof(struct shared_ram) == 0x2000, "struct shared_ram is the board's memory");
_Static_assert(offsetof(struct shared_ram, pad_screen_sound_pages) == 0x700, "screen_sound_pages at its place in the board's memory");
_Static_assert(offsetof(struct shared_ram, bookkeeping) == 0x1F00, "bookkeeping at its place in the board's memory");
extern struct shared_ram *shared;  /* the memory shared with the sound side, through which the game reaches its
                                      bookkeeping */

#pragma pack(push, 1)
/* the sprite list memory: the entries the sprite hardware draws, with colour tables and pixel blocks kept in it too */
struct sprite_ram
{
	struct sprite_entry entries[8192];  /* 8192 sprite list entries: the start entries, the screens' list buffers and
	                                       their halfway copies, and data copied at boot */
};
#pragma pack(pop)
_Static_assert(sizeof(struct sprite_ram) == 0x20000, "struct sprite_ram is the board's memory");
_Static_assert(offsetof(struct sprite_ram, entries) == 0x0, "entries at its place in the board's memory");
extern struct sprite_ram *sprites;  /* the sprite list memory, written by the sprite drawing code */

enum video_ram_registers {
	video_control = 0x0,
	video_line_control = 0x2,
	nbg0_scroll_x = 0x8,
	nbg0_scroll_y = 0xA,
	nbg2_scroll_x = 0x10,
	nbg2_scroll_y = 0x12,
};

#pragma pack(push, 1)
/* the video memory: tile pages, text layer and its font, line tables and the video settings. pad_: areas of the
   video memory between the named ones, reached only through ram_words */
struct video_ram
{
	union
	{
		uint16_t ram_words[0xFF80];  /* the whole video memory before the settings, as words; cleared by
		                                clear_video_ram and written by the kanji text viewer */
		struct
		{
			uint8_t pad_to_text_layer_font[0x18000];
			uint16_t text_layer_font[0x1800];    /* the text layer's character pixels, loaded by load_text_font */
			uint8_t pad_to_line_tables[0x1000];
			uint16_t line_tables[0x1000];        /* tables with a value per screen line, used for line scroll and
			                                        line select by the car select and the road surface */
			uint8_t pad_to_text_layer[0x1000];
			struct text_cell text_layer[0x780];  /* the text layer's cells, 64 to a row, each a character and a
			                                        colour */
		};
	};
	uint16_t registers[0x80];  /* the video settings, numbered by video_ram_registers and written through the
	                              video_register calls */
};
#pragma pack(pop)
_Static_assert(sizeof(struct video_ram) == 0x20000, "struct video_ram is the board's memory");
_Static_assert(offsetof(struct video_ram, text_layer) == 0x1F000, "text_layer at its place in the board's memory");
_Static_assert(offsetof(struct video_ram, text_layer_font) == 0x18000, "text_layer_font at its place in the board's memory");
_Static_assert(offsetof(struct video_ram, ram_words) == 0x0, "ram_words at its place in the board's memory");
_Static_assert(offsetof(struct video_ram, line_tables) == 0x1C000, "line_tables at its place in the board's memory");
_Static_assert(offsetof(struct video_ram, registers) == 0x1FF00, "registers at its place in the board's memory");
extern struct video_ram *video;  /* the video memory, used to write the text layer, fonts and settings */

/* the host part of a struct race_car_rider, a view of race_car's ROM fields at its riders (memory.ROM_VIEWS):
   host_of(race_car_rider) is its object's at its place. unused_: slots of the host part that hold no pointer */
struct race_car_rider_host
{
	const struct car_part_place *seat_places;  /* table of this seat's places by the car's view, from
	                                              race_car_rider_places; also read for the goal scene */
	const void *unused_1[0x3];
};

/* the host part of a struct race_car_spray, a view of race_car's ROM fields at its sprays (memory.ROM_VIEWS):
   host_of(race_car_spray) is its object's at its place. unused_: slots of the host part that hold no pointer */
struct race_car_spray_host
{
	const uint16_t *kind_animations;            /* table of the spray's animation for each kind */
	const struct car_part_place *wheel_places;  /* table of the spray's places by the car's view */
	uint8_t *effect;                            /* the wheel effect in the car's race record this spray shows; a non
	                                               zero value sets the kind */
	const void *unused_3[0x1];
};

/* an object's fields that hold an address in the program ROM, as the pointers the C keeps (memory.ROM_FIELDS): each
   family's in the slot of its offset in the object (offset / 4), so that two families' fields at the same bytes
   share a slot as they share the bytes; host_of(object) is the object's, and the projection puts the addresses into
   the object's bytes by its handler's family. unused_: slots of the host part that hold no pointer */
union object_host
{
	/* the northern lights in the sky: aurora_update slides them in, shows their animations in turn and draws them
	   every other frame */
	struct
	{
		const void *unused_0[0x6];
		union
		{
			const struct aurora_record *record;     /* aurora_record the road's stream starts the northern lights
			                                           with, read by aurora_update */
			const unaligned_int16 *animation_list;  /* next entry of the record's list of animations; a negative
			                                           entry goes back in the list */
		};
	} aurora;
	/* the AUTOMATIC TRANSMISSION panel of the transmission choice (automatic_panel_show), started by
	   transmission_choice_run */
	struct
	{
		const void *unused_0[0x5];
		struct object *choice;        /* the transmission_choice object that started it; its x and y slide the panel */
		const int16_t *palette_list;  /* next palette in transmission_panel_palette_steps, moved on by step_palette
		                                 while automatic is picked */
	} automatic_panel;
	/* a sprite on the background's panorama: backdrop_near_update keeps the near ones, the unused
	   backdrop_far_update the far ones; started with the stage's scenery */
	struct
	{
		const void *unused_0[0x20];
		const struct backdrop_record *data;  /* its backdrop_record in the program's data, read by
		                                        backdrop_near_start and backdrop_far_start */
	} backdrop;
	/* a background sprite that changes between two palettes each frame: unused backdrop_flashing_start sets it up,
	   backdrop_flashing_update runs it */
	struct
	{
		const void *unused_0[0x20];
		const struct backdrop_record *data;  /* its backdrop_record in the program's data, read by
		                                        backdrop_flashing_start */
	} backdrop_flashing;
	/* a landmark on the horizon that grows as the car approaches: backdrop_landmark_start sets it up,
	   backdrop_landmark_update runs it */
	struct
	{
		const void *unused_0[0x20];
		const struct backdrop_record *data;  /* its backdrop_record in the program's data, read by
		                                        backdrop_landmark_start */
	} backdrop_landmark;
	/* a background sprite drawn every other frame so that it looks faint: backdrop_translucent_start sets it up,
	   backdrop_translucent_update runs it */
	struct
	{
		const void *unused_0[0x20];
		const struct backdrop_record *data;  /* its backdrop_record in the program's data, read by
		                                        backdrop_translucent_start */
	} backdrop_translucent;
	/* the arrow of the way taken at a fork, at the bottom of the screen: branch_arrow_update cycles its colours,
	   then grows it and drops it off the screen */
	struct
	{
		const void *unused_0[0x6];
		const int16_t *palette_list;  /* next entry of branch_arrow_palette_steps, the arrow's colour cycle */
	} branch_arrow;
	/* the man by the car in front on the car select's turntable (car_attendant_run), started by car_select_run */
	struct
	{
		const void *unused_0[0x5];
		struct object *car_select;  /* the car select object, read for the turntable's angle and what has been chosen */
	} car_attendant;
	/* the caption of the car in front on the car select (car_caption_show), started by car_select_run; it blinks */
	struct
	{
		const void *unused_0[0x5];
		struct object *car_select;  /* the car select object, read for car_chosen; handed on to car_gears_caption */
	} car_caption;
	/* the gearboxes under the car's caption (car_gears_caption_show), started by car_caption_show; it blinks */
	struct
	{
		const void *unused_0[0x5];
		struct object *car_select;  /* the car select object, set by car_caption_show and read for car_chosen */
	} car_gears_caption;
	/* one letter of the presented car's name, started by car_name_start: waits, slides in from the right, stays and
	   slides out (car_name_letter_update) */
	struct
	{
		const void *unused_0[0x6];
		const int16_t *palette_list;  /* next entry of the colour cycle the letter runs, read by step_palette */
	} car_name_letter;
	/* the picture of the car presented in the attract mode: car_presentation_update draws it, cycles its colours and
	   starts the car's name */
	struct
	{
		const void *unused_0[0x5];
		struct object *staff_credits_code;  /* the object watching the controls for the staff credits code; nothing
		                                       in the C reads it */
	} car_presentation;
	/* the car radio of a screen in a race: car_radio_start sets it up, car_radio_update plays songs and the station,
	   car_radio_talk is its DJ */
	struct
	{
		const void *unused_0[0x6];
		struct object *title;         /* the song title object on the screen, NULL once it is gone */
		const void *unused_7[0x7];
		const uint32_t *remark_list;  /* routines left of the DJ remark list being said, NULL none */
	} car_radio;
	/* the car select (car_select_run, started by car_select_start): turntable, choice of car and transmission; the
	   screen's other objects point to it */
	struct
	{
		const void *unused_0[0x26];
		uint16_t *scroll_x_address;         /* where the first tile layer's horizontal scroll is set: it follows the
		                                       turntable's angle */
		uint16_t *scroll_y_address;         /* where the first tile layer's vertical scroll is set, 0 here */
		uint16_t *rowscroll_address;        /* the line scroll table of the turntable's floor, pages of 1024 lines */
		uint16_t *rowselect_address;        /* the line select table, filled once by car_select_run */
		uint16_t *second_scroll_x_address;  /* where the second tile layer's horizontal scroll is set, slid by
		                                       transmission_choice_run with the panels */
		uint16_t *second_scroll_y_address;  /* where the second tile layer's vertical scroll is set: from 224 down to
		                                       0 as the panels come in */
	} car_select;
	/* the other players on the car select (car_select_entries_run): their car numbers on the LCD and flags over
	   their cars */
	struct
	{
		const void *unused_0[0x5];
		struct object *car_select;      /* the car select object, read by choice_flag_follow for the turntable's
		                                   angle */
		uint8_t *race_order;            /* where the host record's racer_count is, with the race's players after it */
		const void *unused_7[0x19];
		struct object *car_flags[0x8];  /* by car model, the first flag put over that car, NULL none: further
		                                   players' flags stack on it */
	} car_select_entries;
	/* the times at a checkpoint in rows, one per car that has passed it, in passing order: checkpoint_board_update;
	   part of the race's objects */
	struct
	{
		const void *unused_0[0x5];
		uint8_t *passing_order;     /* entry of the screen's checkpoint_order holding the player of the current row */
		uint8_t *checkpoint_count;  /* points at the screen's count of checkpoints passed by its own player */
	} checkpoint_board;
	/* the flag over a car another player has chosen (choice_flag_start, then choice_flag_follow), started by
	   car_select_entries_run */
	struct
	{
		const void *unused_0[0x5];
		struct object *entries;   /* the car_select_entries object, read by choice_flag_follow for the blink and the
		                             turntable */
		struct object *top_flag;  /* on the first flag of a car, the last flag stacked there, which the next one goes
		                             on */
	} choice_flag;
	/* the car number on a choice flag (choice_flag_number_start, then choice_flag_number_follow), started with the
	   flag */
	struct
	{
		const void *unused_0[0x5];
		struct object *flag;  /* the flag it is drawn on */
	} choice_flag_number;
	/* the INSERT COIN(S) message of one round of the coin prompt: appears, animates in and stays
	   (coin_prompt_message_update) */
	struct
	{
		const void *unused_0[0x5];
		struct object *prompt;  /* the coin_prompt object that started the message */
	} coin_prompt_message;
	/* cuts the sprites beyond the road's crests: each frame crest_clip_update puts its clip command in the depth
	   layer of each crest that needs one */
	struct
	{
		const void *unused_0[0xE];
		struct sprite_clip_command *clip_entry;  /* the entry draw_object_command copies into the sprite list: points
		                                            at clip */
	} crest_clip;
	/* the clock of the demo race's captions: demo_captions_run starts each group of captions at its frame */
	struct
	{
		const void *unused_0[0x20];
		const struct demo_caption_cue *timeline;  /* next cue of timeline_1AFC0 to run */
	} demo_captions;
	/* an object of draw mode 6, such as crest_clip_update's clip: draw_object_command copies its ready command into
	   the sprite list */
	struct
	{
		const void *unused_0[0xE];
		struct sprite_clip_command *entry;  /* the command copied into the sprite list, which crest_clip_update sets
		                                       as clip_entry */
	} draw_object_command;
	/* the countdown of the entry time on a seat with no player (entry_countdown_start, then entry_countdown_count) */
	struct
	{
		const void *unused_0[0x5];
		struct object *car_ring;  /* the ring of cars, given the frames left in each second */
	} entry_countdown;
	/* the man waving a chequered flag at each fork and at the goal, run by flagman_update */
	struct
	{
		const void *unused_0[0x6];
		const struct flagman_record *record;  /* its record in the program's data, a struct flagman_record */
	} flagman;
	/* a row of scenery whose palette changes every frame, for flashing lights; set up and run by
	   flashing_scenery_update */
	struct
	{
		const void *unused_0[0x6];
		union
		{
			const struct flashing_scenery_record *record;  /* flashing_scenery_record the road's stream starts it
			                                                  with, read by flashing_scenery_update */
			const unaligned_int16 *palette_cycle;          /* next palette in the record's list, one taken each
			                                                  frame; a negative entry goes back in the list */
		};
		const void *unused_7[0x11];
		const struct item_hit_box *hit_box;  /* box of each item in the record, a struct item_hit_box, for the crash
		                                        check */
	} flashing_scenery;
	/* an actor of the ending scene (car, driver, passenger and others) played from a script by goal_actor_run;
	   started by race_car_start_ending */
	struct
	{
		const void *unused_0[0x5];
		struct object *scene;    /* the screen car's object that started the ending: the actors take its layer, place
		                            and scale from it and set its state to 2 to end the scene */
		const void *unused_6[0x1A];
		const uint16_t *script;  /* next word of the actor's script to play */
		const uint16_t *step;    /* place in the script where the last step began; a repeat goes back to it */
	} goal_actor;
	/* the animals and dancers that go back and forth before a goal's crowd, run by the goal_parade updates */
	struct
	{
		const void *unused_0[0x6];
		const struct goal_parade_record *record;  /* its record in the program's data, a struct goal_parade_record */
	} goal_parade;
	/* a kangaroo that hops across the road ahead of the car, run by kangaroo_update */
	struct
	{
		const void *unused_0[0x6];
		const struct road_crosser_record *record;  /* its record in the program's data, a struct road_crosser_record */
	} kangaroo;
	/* the race information on the cabinet LCD: started by lcd_race_info_start, run by lcd_race_info_update and then
	   lcd_race_info_finish; state 0 is the countdown, later the pages in turn */
	struct
	{
		const void *unused_0[0x6];
		uint8_t *order_list;  /* the host record's race_order, the players' numbers in race order, read by the Order
		                         page */
	} lcd_race_info;
	/* the MANUAL TRANSMISSION panel of the transmission choice (manual_panel_show), started by
	   transmission_choice_run */
	struct
	{
		const void *unused_0[0x5];
		struct object *choice;        /* the transmission_choice object that started it; its x and y slide the panel */
		const int16_t *palette_list;  /* next palette in transmission_panel_palette_steps, moved on by step_palette
		                                 while manual is picked */
	} manual_panel;
	/* scenery that travels across the view once the car comes near (helicopters, birds, trains), run by
	   moving_scenery_update */
	struct
	{
		const void *unused_0[0x6];
		const struct moving_scenery_record *record;  /* its record in the program's data, a struct
		                                                moving_scenery_record */
	} moving_scenery;
	/* the name entry on the cabinet LCD: name_entry_lcd_update writes the time once and the name every frame */
	struct
	{
		const void *unused_0[0x5];
		struct object *name_entry;  /* the name entry object whose time, name and open it reads */
	} name_entry_lcd;
	/* a letter on the name entry's drum, one of 32: name_entry_letter_update places it in perspective by the drum's
	   turn */
	struct
	{
		const void *unused_0[0x5];
		struct object *name_entry;  /* the name entry object whose open, wheel_angle and letter it reads */
	} name_entry_letter;
	/* palettes of the stage's scenery shown in turn: palette_cycle_update, started from
	   stage_background_object_lists; it ends when the background's palettes change again */
	struct
	{
		const void *unused_0[0xE];
		const struct palette_cycle_step *palette_list;  /* the next step of its list of palette_cycle_step */
		const void *unused_F[0x11];
		const struct palette_cycle_record *data;        /* its palette_cycle_record in the program's data */
	} palette_cycle;
	/* a fade of 16 colours from one palette to another, started by start_palette_fade: palette_fade_prepare takes a
	   colour a frame, then palette_fade_step moves them */
	struct
	{
		const void *unused_0[0x6];
		const uint16_t *from;      /* next colour of the starting palette for palette_fade_prepare */
		const uint16_t *to;        /* next colour of the target palette for palette_fade_prepare */
		uint16_t *colour_place;    /* where in colours palette_fade_prepare puts the next colour */
		int8_t *difference_place;  /* where in differences palette_fade_prepare puts the next colour's three values */
		/* upload list of the faded colours, built by start_palette_fade and queued at each step of the fade */
		struct { struct palette_block_list list; struct palette_block_entry entry; } upload;
	} palette_fade;
	/* the number of cars after the place at the bottom left (/2): place_count_update, which also passes place
	   changes to a place_number */
	struct
	{
		const void *unused_0[0x5];
		struct object *number;  /* the place_number object showing the screen's place */
	} place_count;
	/* the screen's car object, run by player_car_update; its state: 0 set up, 1 countdown to the start, 2 driving, 3
	   time up, 4 after the goal, 5 crashing */
	struct
	{
		const void *unused_0[0x1A];
		struct object *hit_other;  /* the traffic object hit (hit_kind 1), cleared on a car's hit; set by hits.c,
		                              read by player_car_update */
	} player_car;
	/* a covered wagon or sleigh behind its animals (pulled_vehicle_update), started by traffic_figure_start_team */
	struct
	{
		const void *unused_0[0x5];
		struct object *leader;                /* the vehicle ahead of it in the team: it ends when that one has ended */
		const struct traffic_record *record;  /* its traffic_record, set by traffic_figure_start_team and read as
		                                         traffic.record */
		const void *unused_7[0x11];
		const struct item_hit_box *hit_box;   /* unused by this name: its hit box is set and read as traffic.hit_box */
	} pulled_vehicle;
	/* the scenery behind the road, run by race_background_update: it sets up the layer, loads and changes the
	   background over as the view turns, and scrolls it */
	struct
	{
		const void *unused_0[0x6];
		uint16_t *scroll_x_address;               /* where the background layer's x scroll is written each frame */
		uint16_t *scroll_y_address;               /* where the background layer's y scroll is written each frame */
		struct tilemap_pages *page_word_address;  /* the background layer's tilemap_pages; the two background
		                                             animations are handed it too */
		struct tilemap_banks *tile_bank_address;  /* the background layer's tile bank */
		const uint32_t *next_page_words;          /* next of background_page_words to put in the layer's page word
		                                             during a change */
		struct tile_page_entry page_list[0xA];    /* the tile pages to load, built from the background's list and
		                                             closed by a negative page */
	} race_background;
	/* waits for the background's palette fades: started by race_background_fade_palettes,
	   race_background_fade_watch_update then clears screen background_fading */
	struct
	{
		const void *unused_0[0x5];
		struct object *background;  /* the object that asked for the fades (race_background_update's); nothing reads
		                               it */
		const void *unused_6[0x1A];
		struct object *fades[0xA];  /* the palette_fade objects in the list's order; each is forgotten (NULL) once it
		                               has ended */
	} race_background_fade_watch;
	/* animation in the lower pages of the background: race_background_lower_animation_cycle, ends when a change of
	   background starts */
	struct
	{
		const void *unused_0[0x8];
		struct tilemap_pages *page_word_address;  /* the background layer's tilemap_pages, whose lower_pages it
		                                             changes */
	} race_background_lower_animation;
	/* animation in the upper pages of the background: race_background_upper_animation_cycle, ends when a change of
	   background starts */
	struct
	{
		const void *unused_0[0x8];
		struct tilemap_pages *page_word_address;  /* the background layer's tilemap_pages, whose upper_pages it
		                                             changes */
	} race_background_upper_animation;
	/* a car of the race as this screen sees it, its own or a rival's: race_car_draw draws it from the player's race
	   record; started by race_cars_start */
	struct
	{
		const void *unused_0[0x20];
		struct race *record;                     /* the player's race record the car is drawn from */
		const void *unused_21[0x3];
		struct race_car_rider_host riders[0x2];  /* the driver (0) and the passenger (1) seated in the car */
		const void *unused_2C[0x4];
		struct race_car_spray_host sprays[0x2];  /* the two sprays at the wheels: spray 2 (0) and spray 1 (1) */
	} race_car;
	/* one of the two people of a race car, shown only while the car has a body without wheels:
	   race_car_occupant_update; started by race_cars_start */
	struct
	{
		const void *unused_0[0x5];
		struct object *car;  /* the race car object it comes out of */
	} race_car_occupant;
	/* the opening of a race: the view comes down from above the start line while its sounds play;
	   race_opening_update */
	struct
	{
		const void *unused_0[0x6];
		const struct sound_cue *sound_list;  /* the sound_cue whose sound plays next */
	} race_opening;
	/* the course's picture behind the ranking: ranking_background_update loads one for each course, fades it and
	   scrolls it */
	struct
	{
		const void *unused_0[0x5];
		struct object *ranking;                 /* the ranking object whose courses_shown and course_over it reads */
		const void *unused_6[0x1A];
		uint8_t *tile_bank_address;             /* where the tile bank of the screen's first tilemap is written */
		uint16_t *pages_address;                /* where the two words of page numbers of the screen's first tilemap
		                                           are written */
		uint16_t *scroll_x_address;             /* where the first tilemap's x scroll is written; moved 3 pixels
		                                           every frame */
		uint16_t *scroll_y_address;             /* where the first tilemap's y scroll is written */
		uint16_t *zoom_x_address;               /* where the first tilemap's x zoom is written, 512 being 1:1 */
		uint16_t *zoom_y_address;               /* where the first tilemap's y zoom is written, 512 being 1:1 */
		uint16_t *zoom_center_x_address;        /* where the x of the first tilemap's zoom centre is written, set to
		                                           0 */
		uint16_t *zoom_center_y_address;        /* where the y of the first tilemap's zoom centre is written, set to
		                                           0 */
		uint16_t *cleared_scroll_x_address;     /* an x scroll that ranking_background_load sets to 0, before it
		                                           writes the picture's starting scroll */
		uint16_t *cleared_scroll_y_address;     /* a y scroll that ranking_background_load sets to 0, before it
		                                           writes the picture's starting scroll */
		uint16_t *second_scroll_x_address;      /* where the second tilemap's x scroll is written, set to 0 */
		uint16_t *second_scroll_y_address;      /* where the second tilemap's y scroll is written, set to 0 */
		struct tile_page_entry page_list[0x5];  /* the picture's four tilemap pages with the screen's page numbers,
		                                           and the entry that closes the list; queued to be unpacked */
	} ranking_background;
	/* the scroll with the course's name on the ranking: ranking_course_banner_update draws it; started by
	   ranking_update */
	struct
	{
		const void *unused_0[0x5];
		struct object *ranking;  /* the ranking object that started it; not read back */
	} ranking_course_banner;
	/* one character of a ranking record line: ranking_record_character_update slides it in, colours it and slides it
	   out */
	struct
	{
		const void *unused_0[0x5];
		struct object *ranking_record;  /* the record line object whose text holds the character */
	} ranking_record_character;
	/* a rider of a race car who makes a gesture when the car gains a place: rider_gesture_update; started by
	   race_cars_start, two a car */
	struct
	{
		const void *unused_0[0x5];
		struct object *car;  /* the race car object the gesture is drawn on */
	} rider_gesture;
	/* what walks across the road as the car comes near, such as the desert camels; run by road_crosser_update */
	struct
	{
		const void *unused_0[0x6];
		const struct road_crosser_record *record;  /* its record in the program's data, a struct road_crosser_record */
	} road_crosser;
	/* the reader that starts the objects along the road from each stage's list, as the road is built; run by
	   road_object_stream_read */
	struct
	{
		const void *unused_0[0x20];
		const struct road_object_stream_entry *stream;  /* next record of the list to read; at a fork, the record
		                                                   holding the lists of both branches */
	} road_object_stream;
	/* a row of identical sprites along the road (scenery, signs): road_row_start sets it up from its record and
	   road_row_draw or its pair form draws it */
	struct
	{
		const void *unused_0[0x6];
		const struct road_row_record *record;  /* its record in the program's data, a struct road_row_record */
		const void *unused_7[0x11];
		const struct item_hit_box *hit_box;    /* box of each item in the record, a struct item_hit_box, read by the
		                                          crash checks */
	} road_row;
	/* the road of the race, run by road_surface_update: it works out the road's lines each frame, picks its tile
	   pages and acts on the road's events */
	struct
	{
		const void *unused_0[0x15];
		uint16_t *page_register;         /* where the road layer's two halves of the page word are written each frame */
		uint16_t *line_scroll_table;     /* the road layer's line scroll table, where each line's x is written */
		uint16_t *line_select_table;     /* the road layer's line select table, where each line's depth and stripe
		                                    are written */
		const void *unused_18[0x5];
		uint16_t *skipped_scroll_place;  /* where in the line scroll table the lines still to fill begin */
		uint16_t *skipped_select_place;  /* where in the line select table the lines still to fill begin */
	} road_surface;
	/* changes the road's tiles for a stretch and back: road_tiles_change_update, started by road_surface when one of
	   its two tile flags turns on */
	struct
	{
		const void *unused_0[0x5];
		struct object *road;  /* the road_surface object whose page_set and page_table it uses */
		const void *unused_6[0x8];
		const uint8_t *data;  /* page numbers and page_table bytes: road_tiles_change_first_data or
		                         road_tiles_change_second_data */
		uint8_t *flag;        /* the road's tile flag it follows: when that is 0 the tiles are changed back */
	} road_tiles_change;
	/* the map of the route after the race: route_map_update shows it, drives the player's car along the legs, zooms
	   out and shows the whole route */
	struct
	{
		const void *unused_0[0x20];
		uint16_t *pages_address;                     /* where the two words of page numbers of the first tilemap (the
		                                                route map) are written */
		uint16_t *scroll_x_address;                  /* where the first tilemap's x scroll is written */
		uint16_t *scroll_y_address;                  /* where the first tilemap's y scroll is written */
		uint16_t *zoom_x_address;                    /* where the first tilemap's x zoom is written, 512 being 1:1 */
		uint16_t *zoom_y_address;                    /* where the first tilemap's y zoom is written, 512 being 1:1 */
		uint16_t *zoom_center_x_address;             /* where the x of the first tilemap's zoom centre is written */
		uint16_t *zoom_center_y_address;             /* where the y of the first tilemap's zoom centre is written */
		uint16_t *register_scroll_x_address;         /* a second place the first tilemap's x scroll is written to,
		                                                the same value from the close-up map on */
		uint16_t *register_scroll_y_address;         /* a second place the first tilemap's y scroll is written to */
		uint8_t *tile_bank_address;                  /* where the first tilemap's tile bank is set; kept, not written
		                                                through by the route map */
		uint16_t *second_pages_address;              /* where the two words of page numbers of the second tilemap
		                                                (the world) are written */
		uint16_t *second_scroll_x_address;           /* where the second tilemap's x scroll is written */
		uint16_t *second_scroll_y_address;           /* where the second tilemap's y scroll is written */
		uint16_t *second_register_scroll_x_address;  /* a second place the second tilemap's x scroll is written to */
		uint16_t *second_register_scroll_y_address;  /* a second place the second tilemap's y scroll is written to */
		uint8_t *second_tile_bank_address;           /* where the second tilemap's tile bank is set; kept, not
		                                                written through by the route map */
	} route_map;
	/* the player's car on the close-up route map: route_map_car_update drives it up from the start, then turns it as
	   the map scrolls under it */
	struct
	{
		const void *unused_0[0x5];
		struct object *route_map;  /* the route map object whose stage it watches */
	} route_map_car;
	/* a sign on the map after the race: route_map_checkpoint_show puts a C.P at the start of a leg or the FINISH at
	   the goal; started by route_map_leg_show */
	struct
	{
		const void *unused_0[0x5];
		struct object *leg;  /* the leg object the sign is placed by */
	} route_map_checkpoint;
	/* one of the 32 animated pictures on the close-up route map (people, animals, vehicles):
	   route_map_landmark_update moves it with the map */
	struct
	{
		const void *unused_0[0x5];
		struct object *route_map;  /* the route map object whose place the picture follows */
	} route_map_landmark;
	/* a leg of the route driven, a red line on the map after the race: route_map_leg_show sets it up and draws it;
	   one per leg, started by route_map_update */
	struct
	{
		const void *unused_0[0x5];
		struct object *map;  /* the route map object whose stage and first_branch it reads */
	} route_map_leg;
	/* the player's car where the red line stops on the map after the race: route_map_leg_car_show places it by its
	   leg */
	struct
	{
		const void *unused_0[0x5];
		struct object *leg;  /* the leg object whose leg number and progress place the car */
	} route_map_leg_car;
	/* a sign on the close-up route map: route_map_sign_update shows C.P where a fork was reached and FINISH at the
	   goal */
	struct
	{
		const void *unused_0[0x5];
		struct object *route_map;  /* the route map object whose place the sign follows */
	} route_map_sign;
	/* Santa's sleigh and reindeer flying back and forth over a goal, run by santa_sleigh_update */
	struct
	{
		const void *unused_0[0x6];
		const struct santa_sleigh_record *record;  /* its record in the program's data, a struct santa_sleigh_record */
	} santa_sleigh;
	/* the heading To Select A Car of the car select (select_car_heading_show), started by car_select_run; it blinks */
	struct
	{
		const void *unused_0[0x5];
		struct object *car_select;  /* the car select object, read for car_chosen; handed on to the instruction
		                               pieces */
	} select_car_heading;
	/* a piece of the instructions under the heading (select_instruction_show), started by select_car_heading_show */
	struct
	{
		const void *unused_0[0x5];
		struct object *car_select;  /* the car select object, read for car_chosen and transmission_chosen */
	} select_instruction;
	/* the blinking hint to shift up at the bottom centre: shift_up_hint_update, started by gear_indicator_update */
	struct
	{
		const void *unused_0[0x5];
		struct object *indicator;  /* the gear indicator object that started the hint, so that it may start another */
	} shift_up_hint;
	/* a song title on the screen: slides in from the right, stays and slides out to the left (song_title_show),
	   started by start_song_title */
	struct
	{
		const void *unused_0[0x6];
		union
		{
			const struct song_title_record *record;  /* the title's record, set by start_song_title and read by
			                                            song_title_show */
			const uint8_t *text;                     /* the title's text, from its record; drawn every frame */
		};
	} song_title;
	/* a row of animated scenery at a goal that repeats a sound, run by sounding_scenery_update */
	struct
	{
		const void *unused_0[0x6];
		const struct sounding_scenery_record *record;  /* its record in the program's data, a struct
		                                                  sounding_scenery_record */
		const void *unused_7[0x11];
		const uint16_t *sound_entry;                   /* points at the sound number of the record, where a plain row
		                                                  keeps its hit box; nothing reads it */
	} sounding_scenery;
	/* the flag of one more player on a car that has one (stacked_choice_flag_start, then stacked_choice_flag_follow) */
	struct
	{
		const void *unused_0[0x5];
		struct object *below;  /* the flag under this one, which it is drawn above */
	} stacked_choice_flag;
	/* watches the controls for a secret code during the car presentation and shows the staff credits
	   (staff_credits_code_watch and _show) */
	struct
	{
		const void *unused_0[0x5];
		struct object *presentation;  /* the car presentation object that started it, whose timer the code lengthens */
		const uint8_t *code_place;    /* the control of staff_credits_code_sequence expected next */
	} staff_credits_code;
	/* the sounds near the end of a stage, then one on passing the checkpoint or goal that depends on leading:
	   stage_end_sounds_update */
	struct
	{
		const void *unused_0[0x6];
		const struct sound_cue *sound_list;  /* the sound_cue whose sound plays next */
	} stage_end_sounds;
	/* a line of the player's place at a stage on the route map, with two players or more: stage_result_line_draw
	   writes it every frame */
	struct
	{
		const void *unused_0[0x8];
		uint8_t *place_address;  /* the player's entry of screen places, the final place drawn big on the RESULT line */
	} stage_result_line;
	/* the balloons let go over the start line as the race starts, run by start_balloon_update */
	struct
	{
		const void *unused_0[0x6];
		const struct start_balloon_record *record;  /* its record in the program's data, a struct
		                                               start_balloon_record */
	} start_balloon;
	/* the man at the start line who waves the chequered flag as the race starts, run by start_flagman_update */
	struct
	{
		const void *unused_0[0x6];
		const struct flagman_record *record;  /* its record in the program's data, a struct flagman_record */
	} start_flagman;
	/* the START banner and its two posts with the signal lights, run by start_gate_update */
	struct
	{
		const void *unused_0[0x6];
		const struct start_gate_record *record;  /* its record in the program's data, a struct start_gate_record */
		const void *unused_7[0x11];
		const struct item_hit_box *hit_box;      /* box in the record, a struct item_hit_box, for the crash check */
	} start_gate;
	/* any object whose colours cycle through a list of palettes with step_palette */
	struct
	{
		const void *unused_0[0x6];
		const int16_t *palette_list;  /* next entry of the list of palettes; step_palette takes it and moves on */
	} step_palette;
	/* fades the stage's colours toward evening after a wait: sunset_fade_start starts the palette fades,
	   sunset_fade_wait waits for them */
	struct
	{
		const void *unused_0[0x6];
		union
		{
			struct object *fades[0x9];  /* the palette_fade objects in the list's order, NULL once ended; a list of
			                               nine puts its last over fade_list, already read by then */
			struct
			{
				const void *unused_6[0x8];
				const struct palette_fade_list *fade_list;  /* the palette fades to start after the wait */
			};
		};
		const void *unused_F[0x11];
		const struct sunset_fade_record *data;  /* its sunset_fade_record in the program's data */
	} sunset_fade;
	/* the helicopter over stage 4's waterfalls (swooping_helicopter_update): comes in sight, dives, then flies off;
	   ends once reached, too far ahead or off the screen */
	struct
	{
		const void *unused_0[0x6];
		const struct swooping_helicopter_record *record;  /* the object's parameter from the stream; the record is
		                                                     read through the pointer kept for it */
	} swooping_helicopter;
	/* the driver of a title car: title_car_driver_update sets up his picture, title_rider_draw draws him on the car */
	struct
	{
		const void *unused_0[0x5];
		struct object *car;  /* the title car object he rides, set by title_car_drive */
	} title_car_driver;
	/* the passenger of a title car: title_car_passenger_update sets up her picture, title_rider_draw draws her on
	   the car */
	struct
	{
		const void *unused_0[0x5];
		struct object *car;  /* the title car object she rides, set by title_car_drive */
	} title_car_passenger;
	/* the OutRunners logo of the title: slides in, starts the pictures around it, flashes and then shines
	   (title_logo_update) */
	struct
	{
		const void *unused_0[0x20];
		const uint16_t *palette_list;  /* next palette of the flash, in title_logo_flash_palettes */
	} title_logo;
	/* the cyan copy of the logo that slides in from the left, flashes and ends (title_logo_copy_update) */
	struct
	{
		const void *unused_0[0x20];
		const uint16_t *palette_list;  /* next palette of the flash, in title_logo_copy_flash_palettes */
	} title_logo_copy;
	/* the view of a title car's driver or passenger that title_rider_draw uses to draw either on the car */
	struct
	{
		const void *unused_0[0x5];
		struct object *car;  /* the title car object the rider is drawn on */
	} title_rider;
	/* the title's director: title_screen_update sets up the background and starts the cars, logo and palm trees, and
	   scrolls the tilemaps */
	struct
	{
		const void *unused_0[0x20];
		const uint16_t *wave_times;         /* next entry of title_logo_car_wave_frames, the frame at which three
		                                       more logo cars start */
		uint8_t *tile_bank_address;         /* where the first tilemap's tile bank is set for this screen; kept by
		                                       the title but not read */
		uint16_t *pages_address;            /* where the first tilemap's pages are set for this screen; kept by the
		                                       title but not read */
		uint16_t *scroll_x_address;         /* where the first tilemap's x scroll is set for this screen; the title
		                                       moves it 8 a frame */
		uint16_t *scroll_y_address;         /* where the first tilemap's y scroll is set for this screen; written
		                                       once at the start */
		uint8_t *second_tile_bank_address;  /* where the second tilemap's tile bank is set for this screen; kept by
		                                       the title but not read */
		uint16_t *second_pages_address;     /* where the second tilemap's pages are set for this screen; kept by the
		                                       title but not read */
		uint16_t *second_scroll_x_address;  /* where the second tilemap's x scroll is set for this screen; the title
		                                       moves it 20 a frame */
		uint16_t *second_scroll_y_address;  /* where the second tilemap's y scroll is set for this screen; written
		                                       once at the start */
	} title_screen;
	/* a traffic car or figure on the road, run by traffic_car_update, traffic_stopping_car_update or
	   traffic_figure_update */
	struct
	{
		const void *unused_0[0x5];
		struct object *leader;               /* unused by this name: the vehicle ahead, which followers and pulled
		                                        vehicles keep under their own names */
		union
		{
			const struct traffic_line_record *line;  /* traffic_line_record a convoy's or team's leader starts with,
			                                            read by its start function */
			const struct traffic_record *record;     /* its traffic_record; a line's leader has its
			                                            traffic_line_record here until its start function replaces it */
		};
		const void *unused_7[0x11];
		const struct item_hit_box *hit_box;  /* box it is hit with, from its sprite record; read by traffic_hit_check */
	} traffic;
	/* a vehicle of a convoy behind its first (traffic_follower_update), started by traffic_car_start_convoy */
	struct
	{
		const void *unused_0[0x5];
		struct object *leader;                /* the vehicle ahead of it in the line: it ends when that one has ended */
		const struct traffic_record *record;  /* its traffic_record, set by traffic_car_start_convoy and read as
		                                         traffic.record */
		const void *unused_7[0x11];
		const struct item_hit_box *hit_box;   /* unused by this name: its hit box is set and read as traffic.hit_box */
	} traffic_follower;
	/* the object that starts the traffic of the leader's stage as it comes into view (traffic_spawner_update) */
	struct
	{
		const void *unused_0[0x6];
		const struct traffic_spawn_entry *list;  /* next entry to start in the stage's traffic list */
	} traffic_spawner;
	/* the choice of transmission (transmission_choice_run), started by car_select_run: panels, their colours and
	   their slide */
	struct
	{
		const void *unused_0[0x5];
		struct object *car_select;  /* the car select object, read for transmission_chosen and the second tile
		                               layer's scroll */
	} transmission_choice;
	/* the label on a transmission panel (transmission_label_follow), started by the panel */
	struct
	{
		const void *unused_0[0x5];
		struct object *panel;  /* the panel it rides on, whose place and palette it takes; it ends with it */
	} transmission_label;
	/* one of the eight cars on the car select's turntable (turntable_car_show), started by car_select_run */
	struct
	{
		const void *unused_0[0x5];
		struct object *car_select;  /* the car select object, read for the turntable's angle and car_chosen */
	} turntable_car;
	/* one of twelve groups of scenery round the car select's turntable (turntable_scenery_show), started by
	   car_select_run */
	struct
	{
		const void *unused_0[0x5];
		struct object *car_select;                       /* the car select object, read for the turntable's angle */
		const struct turntable_scenery_item *item_list;  /* the group's items, closed by one of negative angle */
		const void *unused_7[0x19];
		struct sprite_place *previous_places[0x20];      /* each scenery item's sprite place from its last draw, kept
		                                                    by turntable_scenery_show for the halfway copy */
	} turntable_scenery;
	/* the waiting message of the car select (waiting_banner_show), started by car_select_run once the choices are
	   made */
	struct
	{
		const void *unused_0[0x5];
		struct object *car_select;  /* the car select object, read for entry_over, which changes the message */
	} waiting_banner;
	/* a letter of WELCOME! on the car select (welcome_letter_show), the eight started by welcome_letter_start */
	struct
	{
		const void *unused_0[0x6];
		const int16_t *palette_list;  /* next palette in welcome_letter_palette_steps, moved on by step_palette */
	} welcome_letter;
	struct
	{
		const void *unused_0[0x6];
		const void *parameter;  /* what the road's stream or the traffic list gives a new object, mostly its record;
		                           families read it under their own names */
		const void *unused_7[0x19];
		const void *list_data;  /* data the object list that starts it gives it; families read it under their own
		                           names */
	};
	struct
	{
		const void *unused_before_previous_place[0x14];
		struct sprite_place *previous_place;  /* where the values it was last drawn with are kept (sprite_places),
		                                         for the halfway copy of its sprites */
	};
	struct
	{
		const void *unused_before_parent[0x5];
		struct object *parent;  /* object that started it; families read it under their own names (car_select, leader
		                           and others) */
	};
};

/* a struct car_hit_box's fields that hold an address in the program ROM, as the pointers the C keeps
   (memory.ROM_FIELDS): host_of(car_hit_box) is the car_hit_box's, and the projection puts the addresses into its bytes */
struct car_hit_box_host
{
	struct race *racer_record;  /* the car's race record (the copy every screen reads); its car_flags tell whether it
	                               can be hit */
};

/* a struct depth_list's fields that hold an address in the program ROM, as the pointers the C keeps
   (memory.ROM_FIELDS): host_of(depth_list) is the depth_list's, and the projection puts the addresses into its bytes */
struct depth_list_host
{
	struct sprite_entry *tail;  /* jump entry after the layer's first group, pointed at the next layer by
	                               finish_sprite_list; a pointer in the C's host part */
};

/* a struct object_list's fields that hold an address in the program ROM, as the pointers the C keeps
   (memory.ROM_FIELDS): host_of(object_list) is the object_list's, and the projection puts the addresses into its bytes */
struct object_list_host
{
	struct object *objects[0x7F];  /* the objects on the list in running order; the C keeps them as pointers in the
	                                  host part */
};

/* a struct car's fields that hold an address in the program ROM, as the pointers the C keeps
   (memory.ROM_FIELDS): host_of(car) is the car's, and the projection puts the addresses into its bytes */
struct car_host
{
	struct object *object;                           /* the screen's player_car object, set by player_car_update;
	                                                    read for its state, flags and countdown */
	struct road_segment *window_record;              /* road segment at window_offset, set as the course is built;
	                                                    nothing in the C reads it */
	const struct torque_point *torque_curves;        /* torque points of the car's model and transmission, turned
	                                                    into the force table of each gear */
	const uint8_t *gear_ratios;                      /* ratio of each gear of the car's model and transmission */
	const struct car_handling *handling;             /* handling record of the car's model, set by
	                                                    player_car_load_gears and read by player_car_drive */
	const struct course_entry *course_entry;         /* next course record to read; while waiting at a fork, the one
	                                                    holding its branches */
	const struct crash_entry *crash_table;           /* crash entries of the car's model, one picked by the strength
	                                                    of each hit */
	const struct roadside_surface *surface_entry_1;  /* current entry of the first roadside surface list of the stage */
	const struct roadside_surface *surface_entry_2;  /* current entry of the second roadside surface list of the
	                                                    stage */
};

/* a struct object_area's fields that hold an address in the program ROM, as the pointers the C keeps
   (memory.ROM_FIELDS): host_of(object_area) is the object_area's, and the projection puts the addresses into its bytes */
struct object_area_host
{
	struct object_list *frame_list;             /* the list of this frame's objects, walked by run_objects;
	                                               start_object adds to it */
	struct object **list_first;                 /* the first entry of this frame's list; run_objects works out
	                                               list_end from it */
	struct object_list *next_frame_list;        /* the next frame's list, where run_objects puts the objects still
	                                               alive */
	struct object **list_end;                   /* the place just past this frame's list's last entry; nothing reads
	                                               it */
	struct object_list_host object_lists[0x2];  /* the two object lists, which take turns as this frame's and the
	                                               next frame's */
};

/* a struct palette_upload's fields that hold an address in the program ROM, as the pointers the C keeps
   (memory.ROM_FIELDS): host_of(palette_upload) is the palette_upload's, and the projection puts the addresses into its bytes */
struct palette_upload_host
{
	const void *colour_record;  /* the queued palette_block, or palette_block_list when the entry's list flag is set */
	uint32_t list_flag;         /* top bit set when colour_record is a list of blocks rather than one block; read by
	                               upload_queued_palettes */
};

/* a struct screen's fields that hold an address in the program ROM, as the pointers the C keeps
   (memory.ROM_FIELDS): host_of(screen) is the screen's, and the projection puts the addresses into its bytes */
struct screen_host
{
	struct race *race_copy;                              /* this player's record among race_copies, the copies both
	                                                        screens read */
	struct race *race;                                   /* this player's own race record (races), the one the screen
	                                                        writes */
	struct race *leader_record;                          /* race record of the player in the lead;
	                                                        traffic_spawner_update holds back traffic beyond its
	                                                        sight */
	struct race *last_record;                            /* race record of the player in last place; nothing in the C
	                                                        reads it */
	struct race *ahead_record;                           /* race record of the car one place ahead (itself when
	                                                        first): the catch-up and rival checks read it */
	struct race *behind_record;                          /* race record of the car one place behind (itself when
	                                                        last), read when places change and by the rival checks */
	struct sprite_place *next_sprite_place;              /* where in sprite_places the next sprite's place is kept */
	struct sprite_entry *sprite_list_last;               /* last entry written in the screen's sprite list; new
	                                                        sprites go after it */
	struct sprite_entry *sprite_list_limit;              /* end of the sprite list being built: nothing is added at
	                                                        or past it */
	struct view *shown_view;                             /* the entry of views this frame is drawn from */
	const struct palette_fade_list *road_palette_fades;  /* the palette fade list of the road being driven;
	                                                        road_surface_update starts it and fades back along it */
	struct race *host_record;                            /* race record of the host, which decides places, passes and
	                                                        time; the demo points it at demo_record */
	struct car_hit_box *own_hit_box;                     /* the hit box of this screen's own car among car_hit_boxes;
	                                                        shares its bytes with demo_record */
	const uint8_t *unpack_source;                        /* next packed byte of the request being unpacked */
	const uint8_t *dj_mouth_shapes;                      /* the mouth shapes still to show for the DJ's message being
	                                                        said; none when the DJ is quiet */
	const uint8_t *lcd_scroll_request;                   /* a text to scroll across the LCD, set by anyone who wants
	                                                        one; lcd_update takes it and clears it */
	const uint8_t *lcd_scroll;                           /* next character of the text scrolling into the LCD; none
	                                                        once it is all in */
	uint8_t *traffic_racer_list;                         /* the host record's racer_count followed by its race_order,
	                                                        kept by traffic_spawner_update */
	struct depth_list_host depth_layers[0x201];          /* one chain of sprites per depth; finish_sprite_list links
	                                                        the first 416 into the screen's list */
	struct car_hit_box_host car_hit_boxes[0x8];          /* hit boxes of the racers' cars, built each frame and
	                                                        checked against this screen's own */
	struct car_hit_box_host player_car_hit_box;          /* hit box built from this screen's own car state each
	                                                        frame; nothing in the C reads it */
};

/* a struct unpack_request's fields that hold an address in the program ROM, as the pointers the C keeps
   (memory.ROM_FIELDS): host_of(unpack_request) is the unpack_request's, and the projection puts the addresses into its bytes */
struct unpack_request_host
{
	const uint8_t *packed_data;  /* the packed data, in unpack's format */
};

/* the game's variables the code reaches only by name, and the host parts of its records, in the host's
   memory (host.c's) */

/* what the C keeps in the host's memory beside struct game: the host parts of its records and variables the code
   reaches only by name */
struct world
{
	uint32_t waiting_task_stack;                    /* in the original, the waiting task's stack pointer; nothing in
	                                                   the C gives it a value, it is only cleared */
	uint16_t vblanks_since_start;                   /* vertical blanks counted since the frame loops last started;
	                                                   nothing reads it */
	uint8_t debug_timer_rounds;                     /* counted down every vertical blank; nothing in the C reads it */
	uint16_t sprite_list_buffers;                   /* which of the sprite list buffers come next; finish_sprite_list
	                                                   picks its switch record by it and the screen */
	uint8_t sprite_lists_set_up;                    /* set to 1 by init_sprite_lists; nothing reads it */
	uint8_t single_task;                            /* not 0: one task runs both screens' frames in turn and the
	                                                   vertical blank does not swap tasks; nothing in the C sets it */
	uint8_t game_frame_count;                       /* frames run by screen 1's loop, wrapping at 256; the name entry
	                                                   blinks by it */
	uint8_t send_video_registers;                   /* not 0: the vertical blank sends all of video_registers, then
	                                                   clears it; set when a background or layer setup changes */
	uint8_t task_swapping;                          /* not 0: the vertical blank swaps the two screens' tasks; off
	                                                   for the test mode */
	uint8_t second_task_waiting;                    /* 255 while screen 1's frame sends the link records and waits;
	                                                   second_task_frames then leaves the link alone */
	uint8_t timer_interrupts_left;                  /* timer interrupts left in this video frame to feed the LCD, 34
	                                                   at each vertical blank */
	uint8_t vblank_counter;                         /* vertical blanks counted, wrapping at 256; attract_lamps_update
	                                                   steps the lamps by it */
	uint8_t cleared_on_race_over;                   /* cleared when a race being over sends a screen to the ranking;
	                                                   nothing reads it */
	uint8_t car_numbers[0x8];                       /* each player's car number, indexed by player and taken from the
	                                                   link records; shown as 1-8 and used to pick number pictures */
	uint16_t link_wait_frames_start;                /* the value link_send_records puts into link_wait_frames off
	                                                   ISDN; nothing sets it, so it stays 0 */
	uint16_t total_time_count;                      /* the bookkeeping's total time in progress: gains 17 each
	                                                   vertical blank outside the test mode, a second at each 1000
	                                                   (2000 every 73rd) */
	uint8_t player_count;                           /* players of the race, 2 on a cabinet alone; bounds the loops
	                                                   over the players' race records */
	uint8_t link_off;                               /* 1 when the cabinet plays alone (set so, or no link): no race
	                                                   records go over the link */
	uint8_t link_failed;                            /* 0 the link is good; 1 it was lost; 255 the network check was
	                                                   given up or ended in an error */
	uint16_t link_wait_frames;                      /* frames left of the network check's waits for the link: 3600
	                                                   for the link itself, then 60 more on ISDN */
	uint16_t network_check_blink_counter;           /* frames counted by network_check_blink_text, which flips its
	                                                   text every 16 */
	uint8_t isdn_players_this_side;                 /* ISDN: players on this side of the line, set by
	                                                   isdn_count_players; nothing reads it */
	uint8_t isdn_players_other_side;                /* ISDN: players on the other side of the line, set by
	                                                   isdn_count_players; nothing reads it */
	uint32_t link_wait_count;                       /* ISDN: link timer interrupts since the last message from the
	                                                   link; nothing reads it */
	uint8_t chute_entry_offset;                     /* 0 the seats' two coin chutes are counted apart, 20 the second
	                                                   counts as the first; set by init_coins */
	uint8_t wheel_motor[0x2];                       /* each seat's wheel motor output bits, 0 off; set by crashes and
	                                                   off road, sent by update_lamps when STEERING WHEEL REACTION is
	                                                   on */
	uint8_t switches;                               /* switches held now: bits 0-1 the seats' SERVICE, 2-3 seat 1's
	                                                   coin chutes, 4-5 seat 2's, bit 7 TEST */
	uint8_t previous_switches;                      /* the switches held at the reading before, same bits as switches */
	uint8_t switches_pressed;                       /* switches that went on at this reading, same bits as switches;
	                                                   read for SERVICE and TEST */
	uint8_t switches_released;                      /* switches let go at this reading, same bits as switches; a
	                                                   released coin switch counts its coin */
	uint8_t second_io_chip_port_f;                  /* four low bits of the second input chip's port F, inverted,
	                                                   taken by init_coins; nothing reads them */
	uint8_t seat_1_player;                          /* screen 1's player plus 1, stored beside its packed inputs;
	                                                   nothing reads it */
	uint8_t seat_2_player;                          /* screen 2's player plus 1, stored beside its packed inputs;
	                                                   nothing reads it */
	uint8_t lcd_send_buffer_1[0x10];                /* the 16 characters being sent to screen 1's LCD, a copy of its
	                                                   lcd_text */
	uint8_t lcd_send_buffer_2[0x10];                /* the 16 characters being sent to screen 2's LCD, a copy of its
	                                                   lcd_text */
	uint16_t lcd_restart_frames;                    /* vertical blanks left until the LCDs are started again, a
	                                                   minute apart; a game mode writes 0 to restart them at once */
	uint8_t lcd_send_step;                          /* the next step of the LCD's sending: 0-1 the command, 2-33 the
	                                                   characters' halves, 34 idle */
	uint8_t lcd_busy;                               /* not 0 while the LCDs' output is being written; lcd_refresh
	                                                   waits its turn then */
	uint8_t lcd_init_step;                          /* steps left of the LCDs' start sequence, one each timer
	                                                   interrupt; 0 when not starting */
	uint8_t test_mode_on;                           /* not 0 while the test mode is on; set by the TEST switch,
	                                                   cleared on leaving */
	uint8_t test_mode_flags;                        /* bit 0 the menu is in CONTINUE mode, bit 1 settings changed and
	                                                   to be saved, bit 2 which half of the analog controls is read */
	uint8_t test_mode_cursor;                       /* the menu's item under the cursor: 0 the heading, 1-12 the
	                                                   items */
	uint8_t test_mode_page_cursor;                  /* the line under the cursor on the test mode's current page,
	                                                   counted from 0 */
	uint32_t test_mode_routine;                     /* the function of the test mode's current step, called by
	                                                   test_mode_frame each frame */
	uint8_t test_mode_buttons;                      /* test mode buttons held now, from both seats together: bit 0
	                                                   SERVICE, bit 1 TEST */
	uint8_t test_mode_buttons_previous;             /* the test mode buttons held the frame before */
	uint8_t test_mode_buttons_pressed;              /* test mode buttons that went down this frame: SERVICE moves the
	                                                   cursor, TEST chooses */
	uint8_t test_mode_buttons_released;             /* test mode buttons let go this frame */
	int8_t test_mode_blink_timer;                   /* frames until the test mode's blinking cursor or prompt flips */
	uint8_t sound_test_number_a;                    /* monitor A's place in the sound test's list: the next entry of
	                                                   sound_test_codes to play */
	uint8_t sound_test_number_b;                    /* monitor B's place in the sound test's list: the next entry of
	                                                   sound_test_codes to play */
	uint8_t test_mode_sound_queue_write;            /* where the next test mode sound request goes in
	                                                   test_mode_sound_queue, 0-15 */
	uint8_t test_mode_sound_queue_read;             /* where the next test mode sound request is taken from, 0-15 */
	uint16_t test_mode_sound_queue[0x10];           /* the test mode's ring of sound requests; a high byte set sends
	                                                   it to screen 2; test_mode_send_sound sends one a frame */
	uint8_t test_mode_privilege_mode;               /* the PRIVILEGE MODE shown on the network settings page: 0
	                                                   SLAVE, 1 MASTER */
	union object_host object_area_1_spare_object;   /* the host part of screen 1's spare object (host_of) */
	union object_host object_area_1_objects[0x7C];  /* the host parts of screen 1's objects, one for each slot
	                                                   (host_of) */
	union object_host object_area_2_spare_object;   /* the host part of screen 2's spare object (host_of) */
	union object_host object_area_2_objects[0x7C];  /* the host parts of screen 2's objects, one for each slot
	                                                   (host_of) */
	struct car_host screen_1_car;                   /* the host part of screen 1's car (host_of) */
	struct car_host screen_2_car;                   /* the host part of screen 2's car (host_of) */
	struct object_area_host object_area_1;          /* screen 1's objects and their lists */
	struct object_area_host object_area_2;          /* screen 2's objects and their lists */
	/* the host parts of screen 1's queued palette uploads, one for each place of the queue */
	struct palette_upload_host screen_1_palette_uploads[0x7F];
	/* the host parts of screen 2's queued palette uploads, one for each place of the queue */
	struct palette_upload_host screen_2_palette_uploads[0x7F];
	struct screen_host screen_1;                    /* the first screen's state: its player's game mode, car, view,
	                                                   inputs and sound requests */
	struct screen_host screen_2;                    /* the second screen's state: its player's game mode, car, view,
	                                                   inputs and sound requests */
	/* the host parts of screen 1's queue of packed data to unpack, one for each place */
	struct unpack_request_host screen_1_unpack_queue[0x40];
	/* the host parts of screen 2's queue of packed data to unpack, one for each place */
	struct unpack_request_host screen_2_unpack_queue[0x40];
	/* the text record of the prompt test_mode_blink_prompt blinks, in the same place as test_mode_blink_address */
	const struct test_mode_text_line *test_mode_prompt_text;
	struct text_cell *test_mode_blink_address;      /* the text cell where the test mode's cursor blinks */
};
extern struct world *world;  /* the game's variables: both screens' blocks and objects, the saved settings, the race
                                records and the shared state */
void world_clear(void);
union object_host *object_host(const struct object *object);
struct race_car_rider_host *race_car_rider_host(const struct race_car_rider *race_car_rider);
struct race_car_spray_host *race_car_spray_host(const struct race_car_spray *race_car_spray);
struct car_hit_box_host *car_hit_box_host(const struct car_hit_box *car_hit_box);
struct depth_list_host *depth_list_host(const struct depth_list *depth_list);
struct object_list_host *object_list_host(const struct object_list *object_list);
struct car_host *car_host(const struct car *car);
struct object_area_host *object_area_host(const struct object_area *object_area);
struct palette_upload_host *palette_upload_host(const struct palette_upload *palette_upload);
struct screen_host *screen_host(const struct screen *screen);
struct unpack_request_host *unpack_request_host(const struct unpack_request *unpack_request);
#define host_of(record) _Generic((record), struct object *: object_host, const struct object *: object_host, struct race_car_rider *: race_car_rider_host, const struct race_car_rider *: race_car_rider_host, struct race_car_spray *: race_car_spray_host, const struct race_car_spray *: race_car_spray_host, struct car_hit_box *: car_hit_box_host, const struct car_hit_box *: car_hit_box_host, struct depth_list *: depth_list_host, const struct depth_list *: depth_list_host, struct object_list *: object_list_host, const struct object_list *: object_list_host, struct car *: car_host, const struct car *: car_host, struct object_area *: object_area_host, const struct object_area *: object_area_host, struct palette_upload *: palette_upload_host, const struct palette_upload *: palette_upload_host, struct screen *: screen_host, const struct screen *: screen_host, struct unpack_request *: unpack_request_host, const struct unpack_request *: unpack_request_host)(record)
void host_clear(const void *place, size_t bytes);
void host_clear_to(const void *place, const void *end);

uint16_t eeprom_contents_halfword(const struct eeprom_contents *record, uint32_t number);
void eeprom_contents_set_halfword(struct eeprom_contents *record, uint32_t number, uint16_t value);
uint8_t eeprom_contents_byte(const struct eeprom_contents *record, const void *place);
uint16_t crc16_eeprom_contents(const struct eeprom_contents *record, const void *data, uint32_t byte_count);

void race_from_bytes(struct race *record, const uint8_t *bytes);

void race_state_from_halfwords(struct race_state *record, const uint16_t *halfwords);
void race_state_to_halfwords(const struct race_state *record, uint16_t *halfwords);



/* the arrays of the layers' memories the assets' links lead into, by number (table.c's descriptors) */
enum asset_array
{
	ASSET_ARRAY_NONE,
	ASSET_ARRAY_bookkeeping,
	ASSET_ARRAY_entries,
	ASSET_ARRAY_line_tables,
	ASSET_ARRAY_text_layer,
	ASSET_ARRAY_COUNT
};

#endif
