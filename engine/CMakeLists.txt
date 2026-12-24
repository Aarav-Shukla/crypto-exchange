# Interface only until the order book is approved.
add_library(engine INTERFACE)
target_compile_definitions(engine INTERFACE EXCHANGE_VERSION="${PROJECT_VERSION}")
