- **[Docs home](../home.md)**

# Progress

This is a log of my daily progress with the project.
Due to the nature of my workflow, Git commits don't align exactly with these (since I tend to let uncommitted changes pile up before pusing, so, sorry!)

Also, I counted days based on the hours worked, so breaking a task across 2 actual days was counted as a single day.

## Day 1

- Created base of project by forking from the lab framework
- Updated `CMakeLists`, gutted lab files
- Researched and created base design of game and gameplay flow
- Created base game class

## Day 2

- Updated main game class
- Implemented some base functionalities (card mesh transform and draw, base card class, some utils)
- Improved file structure and pipeline
    - also updated `README`s and these very docs
- Extend input detection to objects
- Learn (through trial and error) that the resolution used by the model matrix is actually `1280x720`
- Added moving cards with mouse
    - initially thought it might be broken due to a weird bug, whereby the left mouse button is considered *right*, and the right button is considered *middle*
    - solved by looking inside `components/camera_input.cpp` and using `IS_BIT_SET` instead
- Began implementing shapes (first up, the almighty hexagon) and researching equations, curves, and text rendering
    - thank god the team created the `components/text_renderer.cpp` but had trouble figuring out some args (at least it was fun to experiment with it!!)
    - attempted to use it both alone and inside a new viewport and it always renders below everything else :(

### Short rant on AI

For my absolutely justified crash-out which I was inspired to put into words at 2 a.m., [go here](againstai.md).
I intended to leave it here, but it turned out to be a bit longer than expected :)

## Day 3

- Added depth-based text rendering (yay!)
    - found that it required disabling `GL_DEPTH_TEST` and implemented via subclass of the framework-provided text renderer
    - later improved custom text renderer by adding a font manager
- Added Hero card class
    - can take actions and has specific attributes
- Added generalized n-gon mesh generation (using n=16 for circle)
- Implemented `CardState` in order to create different cards (effects will be applied based on the state, so that all cards are effectively the same)

## Day 4

- Some name changes and clean-up
- Started implementing a bunch of meshes (i am in physical pain)
- Started improving the general game structure (Scene -> Game -> Players -> Cards)
    - "abstract" class `Scene` is used to pass `Game` to other objects without creating cyclical dependencies

## Day 5

- Mostly finished base meshes, started card-specific meshes
- Better card functionality
- Implemented custom shaders to allow for alpha
    - annoyingly I cannot get rid of some assets such as `plane50.obj` or any of the framework shaders since they are hardcoded into the base class (`SimpleScene`), but they are technically completely unused
- Mostly everything other than actual gameplay finshished