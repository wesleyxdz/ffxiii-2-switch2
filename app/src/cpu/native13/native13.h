// The native functions (native13/<address>.cpp) use the memory macros of the generated code, which live in its
// precompiled header, plus short forms for stack accesses and stores with a card. Those short forms are defined here
// on REX_ADDR_D, so every address is computed exactly as in the generated code of this build.
#pragma once
#include "fnxf_xiii_2_pch.h"

#ifndef REX_LOAD_SP_U32
#define REX_LOAD_SP_U8(r, d) REX_LOAD_D_U8(r, d)
#define REX_LOAD_SP_U16(r, d) REX_LOAD_D_U16(r, d)
#define REX_LOAD_SP_U32(r, d) REX_LOAD_D_U32(r, d)
#define REX_LOAD_SP_U64(r, d) REX_LOAD_D_U64(r, d)
#define REX_LOAD_SP_F32(r, d) RexFloatFromBigEndian(REX_ADDR_D(r, d))
#define REX_STORE_SP_U8(r, d, y) REX_STORE_D_U8(r, d, y)
#define REX_STORE_SP_U16(r, d, y) REX_STORE_D_U16(r, d, y)
#define REX_STORE_SP_U32(r, d, y) REX_STORE_D_U32(r, d, y)
#define REX_STORE_SP_U64(r, d, y) REX_STORE_D_U64(r, d, y)
#define REX_ADDR_SP(r, d) REX_ADDR_D(r, d)
#define REX_RAW_ADDR_SP(x) REX_ADDR_D(x, 0)
#define REX_NATIVE13_CB(store, back, r, d, y) \
  ({ const u32 rex_card_r_ = (u32)(r); store(rex_card_r_, d, y); REX_CARD(rex_card_r_ + (u32)(d) - (u32)(back)); })
#define REX_STORE_D_U8_CB(back, r, d, y) REX_NATIVE13_CB(REX_STORE_D_U8, back, r, d, y)
#define REX_STORE_D_U16_CB(back, r, d, y) REX_NATIVE13_CB(REX_STORE_D_U16, back, r, d, y)
#define REX_STORE_D_U32_CB(back, r, d, y) REX_NATIVE13_CB(REX_STORE_D_U32, back, r, d, y)
#define REX_STORE_D_U64_CB(back, r, d, y) REX_NATIVE13_CB(REX_STORE_D_U64, back, r, d, y)
#endif
