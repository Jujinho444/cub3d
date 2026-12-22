*This project has been created as part of the 42 curriculum by jstrasse, aganz.*

# cub3D

## Description
cub3D is an FPS game inspired by the likes of Wolfenstein 3D. The program uses raycasting to turn a 2D map file into a playable 3D game. The program takes a .cub file as input, displays a 3D labyrinth map, in which the player can move and navigate.

### How it works
cub3D is the evolution of the other 42 curriculum project **so_long**. The main difference is that cub3D renders a 3D first-person game, while **so_long** is in 2D.

To add the 3rd dimension, the project introduces raycasting. To broadly summarize this concept: from the player position, we send one ray per screen column. By computing each ray's direction and the distance to the wall it hits, we can draw a vertical stripe of the right height.

Learning about raycasting introduces various concepts, such as:
- DDA algorithm
- Perspective projection (wall height and width depend on distance)
- Vector calculations
- 3D rendering

In addition, the project aims to refresh and improve:
- Window management
- Event handling
- Colors
- Textures
- The use of a graphical library, 42's own MinilibX

### The .cub file
The program accepts only .cub files.

The map is required to:
- be the last element of the .cub file
- be fully enclosed by walls
- have only one player

Spaces are allowed in the map.

The mandatory part of the project accepts the following elements in the file:
- NO: path to north wall texture. .xpm file required
- SO: path to south wall texture. .xpm file required
- WE: path to west wall texture. .xpm file required
- EA: path to east wall texture. .xpm file required
- F: floor color in R,G,B format, with a value between 0 and 255
- C: ceiling color in R,G,B format, with a value between 0 and 255

In addition, the bonus part accepts the following elements:
- DO: path to door texture. .xpm file required
- SP: path to sprite texture. .xpm file required

SP's texture is a sprite sheet: all animation frames are placed side by side on a single row, and each frame must be square (e.g. 4 frames of 64x64 make a 256x64 sheet). The magenta color (#FF00FF) is used for transparency: pixels of that color are not drawn. The animation runs at `SPRITE_FPS` frames per second (defined in cub3d_bonus.h).

#### Map characters:
The mandatory part requires the following characters to write the map:
- '1': represents a wall
- '0': represents a walkable tile
- 'N'/'S'/'W'/'E': represents the player's starting position and initial looking direction

In addition, the bonus part accepts the following characters:
- 'D': represents a door
- 'A': represents a sprite

Example (mandatory):
```
NO ./path_to_north_texture.xpm
SO ./path_to_south_texture.xpm
WE ./path_to_west_texture.xpm
EA ./path_to_east_texture.xpm
F 18,240,10
C 200,55,170

111111
100001
10N001
100001
111111
```

Example (bonus):
```
NO ./path_to_north_texture.xpm
SO ./path_to_south_texture.xpm
WE ./path_to_west_texture.xpm
EA ./path_to_east_texture.xpm
DO ./path_to_door_texture.xpm
SP ./path_to_sprite_texture.xpm
F 18,240,10
C 200,55,170

111111
10S001
11D111
100001
100A01
111111
```

### Bonus
In addition to the doors and sprites mentioned above, the following features have been implemented as part of the bonus:
- Minimap: displays the player in the map, overlaying the game window. In addition, press M during the game to see the full map
- Wall collisions: player cannot walk through walls
- Mouse for direction: controls the player view with mouse movement (left button must be pressed)
- Animated sprite: sprites in the map are animated

## Instructions

### Requirements
The MinilibX (42's graphical library) is included in the repository and compiled by the Makefile.

### Compilation
```bash
make		# compiles cub3D mandatory part only
make clean	# clean object files
make fclean	# clean object files and executable
make re		# full recompilation
```

```bash
make bonus	# compiles cub3D bonus part
```
### Execution
Run the program with a valid map.
Example:
```bash
$> ./cub3D <map_name.cub>
```

### Controls

|Key           |Action                |
|--------------|----------------------|
|W             |Move forward          |
|S             |Move backward         |
|A             |Move left             |
|D             |Move right            |
|Left arrow    |Look left             |
|Right arrow   |Look right            |
|ESC           |Quit game             |

You can also quit the game by clicking on the close button of the window.

#### Bonus controls

|Key           |Action                |
|--------------|----------------------|
|Space         |Open/close door       |
|M             |Display full map      |

You can control the player's looking direction using the mouse by clicking on the left button and moving the mouse.

## Resources

### References
- [Lode's Computer Graphical Tutorial: Raycasting](https://lodev.org/cgtutor/raycasting.html)
- [42 docs cub3d](https://harm-smits.github.io/42docs/projects/cub3d)
- [42 docs MinilibX](https://harm-smits.github.io/42docs/libs/minilibx)
- [3D Ray-casting Game with Cub3D](https://devabdilah.medium.com/3d-ray-casting-game-with-cub3d-7a116376056a)
- [cub3d](https://hackmd.io/@nszl/H1LXByIE2)
- [DDA Algorithm In Computer Graphics](https://www.nxtwave.in/blog/articles/dda-algorithm-in-computer-graphics)
- [DDA Line generation Algorithm in Computer Graphics](https://www.geeksforgeeks.org/computer-graphics/dda-line-generation-algorithm-computer-graphics/)

### Assets
- Wall textures: by Screaming Brain Studios, [OpenGameArt](https://opengameart.org/content/tiny-texture-pack-1)
- Door texture:
- Zombie sprites: by Bevouliin, [OpenGameArt](https://opengameart.org/content/bevouliin-shadow-skull-game-asset)

### AI usage
AI (Claude and ChatGPT) was used as a learning and support tool during the project. It was used for the following tasks:
- Rephrasing and explaining theory and concepts (raycasting, DDA, vectors)
- Code proofing and debugging

The AI never wrote the project's code. It explained the concepts, we wrote the pseudocode and then the code ourselves, and the AI reviewed it and pointed out mistakes.

Towards the end of the project, AI was used to generate edge-case test maps. All code was written by hand by jstrasse and aganz.
