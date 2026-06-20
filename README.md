# utils.hpp

This is an stb-style single header library, do `#define UTILS_IMPL` in order to define the implementation.

You might need to compile your project with the flag `-std=c++20`, this project uses some elements of modern C++.

# Elements

### Cursor, Source
These are simple text parsing utilities you can initialize with a string containing a text, and can call functions, such as `peek(), next(), skip()` on them.

### log()
Logs stuff in a really professional way, as if you were a compiler (or a wizard).

### slurp_file()
Slurps a file into an std::string, returns \"\" in case of a failure.

### split_ws()
Splits an std::string by whitespace into an std::vector\<std::string\>.
