// clang-format off
#if defined(BENCH_LOG)
  #ifndef BENCH_PRICE
    #define BENCH_PRICE "{}"
  #endif
  #define BENCH_QUOTE(n, e) BENCH_LOG("Quote " n " id={} qty={} price=" BENCH_PRICE, e.id, e.quantity, e.price)
  #define BENCH_ORDER(n, e) BENCH_LOG("Order " n " id={} client={}", e.id, e.text)
  #define BENCH_ROUTE(n, e) BENCH_LOG("Route " n " id={} venue={} qty={}", e.id, std::string_view{e.text}, e.quantity)
  #define BENCH_FILL(n, e) BENCH_LOG("Fill " n " id={} qty={}", e.id, e.quantity)
  #define BENCH_TRADE(n, e) BENCH_LOG("Trade " n " id={} qty={} price=" BENCH_PRICE " symbol={}", e.id, e.quantity, e.price, e.text)
#elif defined(BENCH_STREAM)
  #define BENCH_QUOTE(n, e) BENCH_STREAM << "Quote " n " id=" << e.id << " qty=" << e.quantity << " price=" << e.price
  #define BENCH_ORDER(n, e) BENCH_STREAM << "Order " n " id=" << e.id << " client=" << e.text
  #define BENCH_ROUTE(n, e) BENCH_STREAM << "Route " n " id=" << e.id << " venue=" << BENCH_VIEW(e.text) << " qty=" << e.quantity
  #define BENCH_FILL(n, e) BENCH_STREAM << "Fill " n " id=" << e.id << " qty=" << e.quantity
  #define BENCH_TRADE(n, e) BENCH_STREAM << "Trade " n " id=" << e.id << " qty=" << e.quantity << " price=" << e.price << " symbol=" << e.text
#elif defined(BENCH_PRINTF)
  #define BENCH_QUOTE(n, e) BENCH_PRINTF("Quote " n " id=" BENCH_UINT " qty=" BENCH_UINT " price=%.3f", e.id, e.quantity, e.price)
  #define BENCH_ORDER(n, e) BENCH_PRINTF("Order " n " id=" BENCH_UINT " client=%s", e.id, BENCH_STRING(e.text))
  #define BENCH_ROUTE(n, e) BENCH_PRINTF("Route " n " id=" BENCH_UINT " venue=%s qty=" BENCH_UINT, e.id, BENCH_STRING(e.text), e.quantity)
  #define BENCH_FILL(n, e) BENCH_PRINTF("Fill " n " id=" BENCH_UINT " qty=" BENCH_UINT, e.id, e.quantity)
  #define BENCH_TRADE(n, e) BENCH_PRINTF("Trade " n " id=" BENCH_UINT " qty=" BENCH_UINT " price=%.3f symbol=%s", e.id, e.quantity, e.price, BENCH_STRING(e.text))
#endif
// clang-format on

// The switch selects a never-inlined timed function before its first timestamp. A burst has
// 20 direct calls in that function, with no per-call dispatch or random number generation.
auto log_func = [&](size_t block, bench_payload_t const& payload) -> uint64_t
{
  // clang-format off
  #define BENCH_BEGIN(index) case index: return bench_timed_calls([&](bench_payload_t const& events) {
  #define BENCH_END() }, payload);
  #if defined(BENCH_TIMER_ONLY)
    #define BENCH_CALL(number, slot, kind) \
      { [[maybe_unused]] uint64_t volatile sink = events[slot].id + events[slot].quantity + number; } \
      bench_compiler_barrier();
  #else
    #define BENCH_CALL(number, slot, kind) BENCH_##kind(#number, events[slot]); bench_compiler_barrier();
  #endif

  #if defined(BENCH_SCENARIO_SINGLE)
    #define BENCH_BLOCK_BEGIN(block)
    #define BENCH_SITE(id, slot, kind) BENCH_BEGIN(id) BENCH_CALL(id, 0, kind) BENCH_END()
    #define BENCH_BLOCK_END()
  #else
    #define BENCH_BLOCK_BEGIN(block) BENCH_BEGIN(block)
    #define BENCH_SITE(id, slot, kind) BENCH_CALL(id, slot, kind)
    #define BENCH_BLOCK_END() BENCH_END()
  #endif

  switch (block)
  {
    #include "many_sites.def"
  }
  std::abort();

  #undef BENCH_BLOCK_END
  #undef BENCH_SITE
  #undef BENCH_BLOCK_BEGIN
  #undef BENCH_CALL
  #undef BENCH_END
  #undef BENCH_BEGIN
  // clang-format on
};

#undef BENCH_PRICE
#undef BENCH_QUOTE
#undef BENCH_ORDER
#undef BENCH_ROUTE
#undef BENCH_FILL
#undef BENCH_TRADE
