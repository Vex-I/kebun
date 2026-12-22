# Kebun 
A pomodoro timer that creates a unique tree for each session that you complete.
Inspired by [harmoneer/taman](https://www.github.com/harmoneer/taman), except I used procedurally
generated tree for each session.

The trees generated here uses the Lindenmayer System, where, from a randomized
grammar string, it recursively replaces each characters which is then
interpreted. Read more [here](https://lsystem.club/).

I initially tried to use a literal tree data structure that procedurally expands
and split as time went on, but found the result lacking. This led me down to
consider Weber-Penn Model, but I deem it too complex for such a simple app
(might revisit it though.)

## Demo

![demo](./docs/demo.gif)

## Usage
Needs CMake, a C++20 compiler, and ncurses. To build and install the binary:

```sh
cmake -B build
cmake --build build
cmake --install build --prefix ~/.local
```

Then run 

```sh 
kebun
```

See [docs/Usage.md](docs/Usage.md) for the controls. Your trees and settings
are kept in `~/.kebun`.
