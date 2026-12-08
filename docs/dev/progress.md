- **[Docs home](../home.md)**

# Progress

This is a log of my daily progress with the project.
Due to the nature of my workflow, Git logs don't align exactly with these (since I tend to let changes pile up before committing, so, sorry!)

Days were counted based on the hours worked. The total time was close to 3 weeks in real time.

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
        - later still it turned out that this is still buggy but there is no obvious/easy way to fix it, possibly an entirely new text rendering engine is needed (although the framework implementation is pretty much the standard way to do it so I have no idea how I could improve it at this point)
        - and yes i am aware it probably has to do with the z-buffer but i am NOT implementing that in this homework :mending_heart:
- Added Hero card class
    - can take actions and has specific attributes
- Added generalized n-gon mesh generation (using n=16 for circle)
- Implemented `CardState` in order to create different cards (effects will be applied based on the state, so that all cards are effectively the same)

## Day 4

- Some name changes and clean-up
- Started implementing a bunch of meshes (i am in physical pain)
- Started improving the general game structure (Scene -> Game -> Player -> Card)
    - "abstract" class `Scene` is used to pass `Game` to other objects without creating cyclical dependencies

## Day 5

- Mostly finished base meshes, started card-specific meshes
- Better card functionality
- Implemented custom shaders to allow for alpha
    - annoyingly I cannot get rid of some assets such as `plane50.obj` or any of the framework shaders since they are hardcoded into the base class (`SimpleScene`), but they are technically completely unused
- Mostly everything other than actual gameplay finshished

## Day 6

- Heavily upgraded the gameplay functionalities
    - expanded dice, cards, players, and the base game class
    - improved relations/communication between objects
        - `Game` controls `Player`s, which hold `Dice` and `Card`s, which see the `Scene`
- Started implementing turn flow
- Started creating cards
- Added a ton of objects rendering relative to other objects
    - with text specifically (as mentioned on *Day 3*) I also found that it uses (`RenderText`) a different coordinate system than the meshes (`RenderMesh2D`), so an ugly conversion is needed when drawing text based on a card

## Day 7

- Improved player visibility decisions
- Added dice rolling animation :3

## Day 8

- It's time I finished this already...
- Attempted to add more mesh ctors but settled on creating them inside the card instead
- Created hero and card models
- Added effects finally
- At least my ~1.5 days of slacking since ""Day 7"" paid off with more productivity
- Began designing card meshes

## Day 9

- Finished card meshes
- Nearly all gameplay and effects implemented
- Testing and bug fixes

## Day 10

- Implemented AI opponent
- Testing and bug fixes

## Post-launch

I also did more bug fixes and AI balance changes after the deadline,
however these had no actual effect on the core gameplay and were mostly QoL
(i.e. the game could be considered already finished, I am just nitpicky about some things).