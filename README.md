I consider this project a tech demo based off of an idea for a game I had a while back. I originally made it without AI in Python. For this project, I decided to port it to C++ and tidy it up a bit.

## Controls:
A / D: Move

Space: Jump

L-Click: Attack (no functionality)


S + Jump: drop down semi-solid platforms


U: quick load main room, or enemy room while in main room

I: toggle camera box visibility (Areas that govern camera boundaries and effects)

esc: freeze game



The following was a template written by an AI that had somewhat limited info on this repo, hopefully it works
## Building from Source
Requires **CMake 3.20+** and a **C++17** compiler (MSVC, GCC, or Clang)

```bash
git clone https://github.com/WarpedWaffle/platform_project
cd platform_project
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
