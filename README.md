# raylib-pong
<img align="center" style="width:500px" src="./images/screenshot.png" width="500px">

Just a simple project I made for fun to test the [Raylib](https://www.raylib.com/) graphical library.

It is indeed pretty cool.

This project was based on the Raylib quickstart repo:
```
https://github.com/raylib-extras/raylib-quickstart.git
```

# Build (Linux)
Adapted from [raylib-quickstart](https://github.com/raylib-extras/raylib-quickstart.git). For building in other operating systems, check the original repo.
1. CD into the build folder
2. run `./premake5 gmake`
3. CD back to the root
4. Build using `make`
    * For debugging:
    ```bash
    make
    ```
    * For release:
    ```
    make config=release_x64
    ```
or whatever architecture you got. See the [Makefile](./Makefile) for details on whats supported.

# Run
For debugging:
```bash
./bin/Debug/pong
```
For release:
```bash
./bin/Release/pong
```