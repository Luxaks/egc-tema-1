# Graphics Invokation TCG

Submission for the first assignment in the Graphics course at UPB, 2026 semester. In accordance with the card game theme, my game is based on Genshin Impact's [Genius Invokation TCG](https://genshin.hoyoverse.com/en/news/detail/104475).

This project uses the [UPB Graphics Framework](https://github.com/UPB-Graphics/gfx-framework/) for the EGC (Elements of Computer Graphics) course and laboratory. Many thanks to the team for all their hard work!

You can check out the [documentation](docs/home.md) for more information.

This project is hosted on my [GitHub](https://github.com/Luxaks/egc-tema-1/).

## Prerequisites

If you are new to this project, go to the [tutorial](docs/user/prerequisites.md) to make sure you have all the dependencies on your computer.

However, chances are you are either one of my classmates, or part of the EGC team. So you probably have these already installed :)

## Building and running

Open a terminal, go into the root folder of the project, and do the following:

1. `mkdir build && cd build` (create the build directory)
2. `cmake ..` (generate the makefiles)
3. `cmake --build .` , or just `make` on Linux and macOS (compile the project)

***Note:*** If, on Windows, `cmake ..` gives you errors that include the phrase `Permission denied`, try moving the framework on the top-level (directly in `C:`) or create another drive partition (for example `D:`) and move it there.

To run the application, simply run `./bin/Debug/EGC_Tema1_GITCG` inside the `build` directory (note that on Windows you need `\` backslashes instead!)

Alternatively, if you are on Windows using Visual Studio, you can open the `.sln` file (after generating it at step 2), press `Ctrl+Shift+B` to build, and `F5` to compile and run.

If you don't know how to play, you can find out [here](docs/user/gameplay.md).

## License

This project is available under the [MIT][ref-mit] license; see [LICENSE.md](LICENSE.md) for the full license text.
This project also includes external libraries that are available under a variety of licenses; see [LEGAL.txt](LEGAL.txt)
for the full license texts and legal notices.


[ref-mit]: https://opensource.org/licenses/MIT
