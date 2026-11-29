#ifndef _wh_header_core_avx_
#define _wh_header_core_avx_

#include<wh-core/os.h>

extern void wh_avx_u_store_i8();
extern void wh_avx_u_store_i16();
extern void wh_avx_u_store_i32();
extern void wh_avx_u_store_i64();
extern void wh_avx_u_store_i128();

extern void wh_avx_u_store_u8();
extern void wh_avx_u_store_u16();
extern void wh_avx_u_store_u32();
extern void wh_avx_u_store_u64();
extern void wh_avx_u_store_u128();

extern void wh_avx_u_load_i8();
extern void wh_avx_u_load_i16();
extern void wh_avx_u_load_i32();
extern void wh_avx_u_load_i64();
extern void wh_avx_u_load_i128();

extern void wh_avx_u_load_u8();
extern void wh_avx_u_load_u16();
extern void wh_avx_u_load_u32();
extern void wh_avx_u_load_u64();
extern void wh_avx_u_load_u128();

extern void wh_avx_init();

#endif /* _wh_header_core_avx_ */
