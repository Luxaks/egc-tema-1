# Home

This is the (updated) documentation of the project, containing user tutorials and development progress.

## Installation tutorial

You can go to [this page](user/prerequisites.md) in order to find the required dependencies for building and running the application.

### Graphics capabilities

This project requires OpenGL version ***3.3 core profile*** or newer (version over ***4.3 core profile*** preferred). If you have a computer manufactured within the last few years, you should be safe. ***If you're not sure,*** follow the steps in [this guide](user/capabilities.md) to find out.

## Gameplay tutorial

In general, my recreation attempts to implement most of the base mechanics in the original game, with a few caveats mentioned below.
If you are unfamiliar with the gameplay of GI TCG, you can find a guide on [this page](user/gameplay.md).

## Development

You can see a list of sources [here](dev/sources.md).
You can read about my progress [here](dev/progress.md).

### Issues

* text rendering is bad and aliased (and can get messed up by the z-buffer)
* transparency doesn't always work (also due to lacking z-buffer management)
* game features
    * cannot reroll dice
    * cannot apply some effects (e.g. equipment cards on inactive characters)
    * need to select dice before playing cards (rather than selecting at the moment of playing)
    * deck editing currently unavailable (maybe will add later)
    * card selection very limited (only 7 heroes, only handful of action cards)
* graphics are limited due to only using a handful of meshes (kinda required)
    * cards suffer the most, im sorry you cannot see your favourite waifus in my game :(