# qtutilities
Common Qt related C++ classes and routines used by my applications such as dialogs, widgets and models.

## Build instructions
Qt utilities depends on c++utilities and is built in the same way. So check out this repository for further
instructions. The documentation for various CMake variables influencing the build is also provided in the
c++utilities repository.

The library also depends on the following Qt modules (only the latest Qt 5 and Qt 6 version tested):
core, gui, widgets

Some header files also require further Qt modules.

### Rust-based tools
The optional `icontool` for bundling icon themes and `translator` for automatic translations require Rust.
These tools can be built and used independently of the CMake build script and C++ library.

* `icontool`: Allows creating Qt resource files for XDG icon themes to bundle them in Qt applications.
* `translator`: Allows automated translations of [TS files](https://doc.qt.io/qt-6/linguist-ts-file-format.html)
  using Google Translator or an LLM via an OpenAI compatible API endpoint.

Check out the README of c+utilities general information on how to build Rust-based tools.

## Copyright notice and license
Copyright © 2015-2026 Marius Kittler

All code is licensed under [GPL-2-or-later](LICENSE).
