/*
 * interface.h
 *
 *  Created on: 2010-4-28
 *      Author: Argon
 */

#ifndef OCGAPI_H_
#define OCGAPI_H_

#include "common.h"

#if defined(OCGCORE_EXPORT_FUNCTIONS)
#if defined(__EMSCRIPTEN__)
#include <emscripten/emscripten.h>
#define OCGCORE_API EMSCRIPTEN_KEEPALIVE
#elif defined(_WIN32)
#define OCGCORE_API __declspec(dllexport)
#else
#define OCGCORE_API [[gnu::visibility("default")]]
#endif
#else
#define OCGCORE_API
#endif

struct card_data;

typedef uint8_t* (*script_reader)(const char* script_name, int* len);
typedef uint32_t (*card_reader)(uint32_t code, card_data* data);
typedef uint32_t (*message_handler)(intptr_t pduel, uint32_t msg_type);

uint8_t* read_script(const char* script_name, int* len);
uint32_t read_card(uint32_t code, card_data* data);
uint32_t handle_message(void* pduel, uint32_t message_type);

#ifdef __cplusplus
extern "C" {
#endif

OCGCORE_API void set_script_reader(script_reader f);
OCGCORE_API void set_card_reader(card_reader f);
OCGCORE_API void set_message_handler(message_handler f);

OCGCORE_API intptr_t create_duel(uint_fast32_t seed);
OCGCORE_API intptr_t create_duel_v2(uint32_t seed_sequence[]);
OCGCORE_API intptr_t create_duel_ex(uint_fast32_t seed, uint32_t create_flags);
OCGCORE_API intptr_t create_duel_v2_ex(uint32_t seed_sequence[], uint32_t create_flags);
OCGCORE_API void start_duel(intptr_t pduel, uint32_t options);
OCGCORE_API void end_duel(intptr_t pduel);
OCGCORE_API void set_player_info(intptr_t pduel, int32_t playerid, int32_t lp, int32_t startcount, int32_t drawcount);
OCGCORE_API void get_log_message(intptr_t pduel, char* buf);
OCGCORE_API int32_t get_message_length(intptr_t pduel);
OCGCORE_API int32_t get_message(intptr_t pduel, uint8_t* buf);
OCGCORE_API uint32_t process(intptr_t pduel);
OCGCORE_API void new_card(intptr_t pduel, uint32_t code, uint8_t owner, uint8_t playerid, uint8_t location, uint8_t sequence, uint8_t position);
OCGCORE_API void new_tag_card(intptr_t pduel, uint32_t code, uint8_t owner, uint8_t location);
OCGCORE_API int32_t query_card(intptr_t pduel, uint8_t playerid, uint8_t location, uint8_t sequence, uint32_t query_flag, uint8_t* buf, int32_t use_cache);
OCGCORE_API int32_t query_field_count(intptr_t pduel, uint8_t playerid, uint8_t location);
OCGCORE_API int32_t query_field_card(intptr_t pduel, uint8_t playerid, uint8_t location, uint32_t query_flag, uint8_t* buf, int32_t use_cache);
OCGCORE_API int32_t query_field_info(intptr_t pduel, uint8_t* buf);
OCGCORE_API void set_responsei(intptr_t pduel, int32_t value);
OCGCORE_API void set_responseb(intptr_t pduel, uint8_t* buf);
OCGCORE_API int32_t preload_script(intptr_t pduel, const char* script_name);
OCGCORE_API uint8_t* default_script_reader(const char* script_name, int* len);

// koishi specific
OCGCORE_API int32_t get_registry_value(intptr_t pduel, const char* key, uint8_t* out_buf);
OCGCORE_API void set_registry_value(intptr_t pduel, const char* key, const char* value);
OCGCORE_API int32_t get_registry_keys(intptr_t pduel, uint8_t* out_buf);
OCGCORE_API void clear_registry(intptr_t pduel);
OCGCORE_API int32_t dump_registry(intptr_t pduel, uint8_t* out_buf);
OCGCORE_API void load_registry(intptr_t pduel, const uint8_t* in_buf, int32_t in_len);
OCGCORE_API int32_t get_lua_coverage_dump_size(intptr_t pduel, const char* name);
OCGCORE_API int32_t dump_lua_coverage(intptr_t pduel, const char* name, uint8_t* out_buf, int32_t out_len);
OCGCORE_API int32_t get_all_lua_coverages_dump_size(intptr_t pduel);
OCGCORE_API int32_t dump_all_lua_coverages(intptr_t pduel, uint8_t* out_buf, int32_t out_len);
OCGCORE_API void clear_lua_coverage(intptr_t pduel, const char* name);
OCGCORE_API void clear_all_lua_coverages(intptr_t pduel);

#ifdef __cplusplus
} /* end of the 'extern "C"' block */
#endif

#endif /* OCGAPI_H_ */
