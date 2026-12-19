/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aganz <aganz@student.42lausanne.ch>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:12:21 by jstrasse          #+#    #+#             */
/*   Updated: 2026/12/19 01:46:49 by aganz            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include "mlx/mlx.h"
# include "libft/libft.h"
# include <X11/X.h>
# include <errno.h>
# include <fcntl.h>
# include <math.h>
# include <stdbool.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <stdio.h>
# include <sys/time.h>

//define windows
# define WIN_WIDTH 1920
# define WIN_HEIGHT 1080

//define keys
# define KEY_W		119
# define KEY_A		97
# define KEY_S		115
# define KEY_D		100
# define KEY_LEFT	65361
# define KEY_RIGHT	65363
# define KEY_ESC	65307
# define KEY_M		109
# define KEY_SPACE	32

//define mouse
# define MOUSE_SENSITIVITY	0.003

//define speed
# define MOVE_SPEED 3.0
# define ROT_SPEED 2.0
# define CAMERA_PLANE_LENGTH 0.66
# define AXIS_X 0
# define AXIS_Y 1
# define COLOR_UNSET -1
# define WALL_MARGIN 0.2
# define MIN_PERP_WALL_DIST 0.0001
# define MAX_DELTA_TIME 0.05 // Delta time = seconds passed since last frame
# define MINIMAP_SIZE 360
# define MINIMAP_MARGIN 20
# define MINIMAP_TILE 24
# define MAP_WALL_COLOR 0x000000
# define MAP_VOID_COLOR 0xFFFFFF
# define MAP_FLOOR_COLOR 0x00129A
# define MAP_PLAYER_COLOR 0xEB3324
# define MAP_FOV_COLOR 0xFFFD55
# define MAP_FOV_RAYS 160
# define DOOR_CLOSED 'D'
# define DOOR_OPEN 'O'
# define DOOR_REACH 1.0
# define MAP_DOOR_OPEN_COLOR 0x17BF09
# define MAP_DOOR_CLOSED_COLOR 0x9E0707
# define SPRITE_CHAR 'A'
# define SPRITE_FPS 3
# define SPRITE_MIN_DEPTH 0.2
# define TRANSPARENT_COLOR 0xFF00FF

typedef enum e_wall_side
{
	NORTH,
	SOUTH,
	WEST,
	EAST,
	DOOR,
	SPRITE,
	TEX_COUNT
}			t_wall_side;

typedef enum e_identifier
{
	FLOOR = TEX_COUNT,
	CEILING,
	ID_COUNT
}			t_identifier;

typedef struct s_vector
{
	double	x;
	double	y;
}				t_vector;

typedef struct s_point
{
	int	x;
	int	y;
}				t_point;

typedef struct s_img
{
	char	*data_address;
	void	*img_ptr;
	int		bits_per_pixel;
	int		size_line;
	int		endian;
	int		width;
	int		height;
}				t_img;

typedef struct s_ray
{
	double			perp_wall_dist;
	t_point			current_cell;
	t_wall_side		wall_side;
	double			wall_hit_x;
	t_vector		delta_dist;
	t_vector		side_dist;
	t_point			step;
	t_vector		direction;
	int				hit_axis;
}				t_ray;

typedef struct s_column
{
	int			draw_start;
	int			draw_end;
	t_img		*texture;
	int			tex_x;
	double		tex_y;
	double		tex_step;
}				t_column;

typedef struct s_keys
{
	int	w;
	int	a;
	int	s;
	int	d;
	int	left;
	int	right;
}				t_keys;

typedef struct s_player
{
	t_vector	position;
	t_vector	direction;
	t_vector	camera_plane;
}				t_player;

typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
}				t_map;

typedef struct s_map_view
{
	t_img		*img;
	t_vector	center_cell;
	t_vector	center_px;
	int			tile_size;
	t_point		size_px;
}				t_map_view;

typedef struct s_cell_range
{
	t_point	start;
	t_point	end;
}				t_cell_range;

typedef struct s_sprite
{
	t_vector	position;
	double		distance;
}				t_sprite;

typedef struct s_sprite_view
{
	double	depth;
	int		size;
	int		real_left;
	int		real_top;
	t_point	start;
	t_point	end;
}				t_sprite_view;

typedef struct s_scene
{
	int			floor_color;
	int			ceiling_color;
	char		*texture_path[TEX_COUNT];
	char		start_orientation;
	t_vector	start_position;
	t_map		map;
}				t_scene;

typedef struct s_mlx
{
	void	*mlx_ptr;
	void	*window_ptr;
	t_img	frame_buffer;
	t_img	minimap_buffer;
}				t_mlx;

typedef struct s_game
{
	t_img		textures[TEX_COUNT];
	t_mlx		mlx;
	t_player	player;
	t_keys		keys;
	t_scene		scene;
	double		last_frame_time;
	double		z_buffer[WIN_WIDTH];
	int			mouse_x;
	int			mouse_enabled;
	t_map_view	minimap_view;
	t_map_view	full_map_view;
	bool		show_full_map;
	t_sprite	*sprites;
	int			sprite_count;
}				t_game;

// INIT
/*init_bonus.c*/
void			init_scene(t_scene *scene);
void			init_minimap_view(t_map_view *view, t_img *img);
void			init_game(t_game *game);
void			init_full_map_view(t_map_view *view, t_map *map, t_img *img);
void			init_player(t_game *game);
/*mlx_init_bonus.c*/
int				init_mlx(t_game *game);
int				init_image(void *mlx_ptr, t_img *img, int width, int height);
/*texture_init_bonus.c*/
int				load_texture(void *mlx_ptr, char *path, t_img *img);
int				init_textures(t_game *game);

// PARSING
/*parse_file_bonus.c*/
char			**append_line(char **lines, char *line);
char			**read_file(int fd);
char			**load_file(char *path);
int				parse_content(char **lines, t_scene *scene);
int				parse_file(char *path, t_scene *scene);
/*path_validation_bonus.c*/
int				check_extension(char *filename);
int				check_not_directory(char *filename);
// identifiers
/*colors_bonus.c*/
int				read_component(char *string, int *i, int *component);
int				parse_color(char *value);
/*identifiers_utils_bonus.c*/
int				get_identifier(char *line);
int				is_id_set(t_scene *scene, int id);
int				all_id_found(t_scene *scene);
/* parse_identifier_bonus.c*/
char			*extract_value(char *line, int id);
int				store_value(t_scene *scene, int id, char *value);
int				parse_line(char *line, t_scene *scene);
int				parse_identifiers(char **lines, t_scene *scene);
// map
/*door_bonus.c*/
int				check_doors(t_scene *scene);
void			activate_door(t_game *game);
/*map_utils_bonus.c*/
int				line_length(char *line);
int				is_player_char(char c);
int				is_walkable(char c);
int				set_player_start(t_scene *scene, char c, int y, int x);
int				has_void_neighbour(char **grid, int y, int x);
/*map_validation_bonus.c*/
int				check_map_chars(t_map *map);
int				check_map_closed(t_map *map);
int				is_valid_map_char(char c);
int				find_player(t_scene *scene);
int				validate_map(t_scene *scene);
/*parse_map_bonus.c*/
int				get_map_size(char **lines, int start, t_map *map);
char			*create_padded_row(int width);
int				build_map_grid(char **lines, int start, t_map *map);
int				is_map_line(char *line);
/*sprite_bonus.c*/
int				check_sprites(t_scene *scene);
int				count_sprites(t_map *map);
int				init_sprites(t_game *game);

// GAME
/*game_loop_bonus.c*/
int				game_loop(t_game *game);
/*events_bonus.c*/
int				handle_keypress(int keycode, t_game *game);
int				handle_keyrelease(int keycode, t_game *game);
/*player_bonus.c*/
void			update_player(t_game *game, double delta_time);
/*mouse_bonus.c*/
void			rotate_player(t_player *player, double angle);
int				handle_mouse_move(int x, int y, t_game *game);
int				handle_mouse_press(int button, int x, int y, t_game *game);
int				handle_mouse_release(int button, int x, int y, t_game *game);
void			update_mouse_move(t_game *game);

// RENDER
// Map
/*map_bonus.c*/
void			draw_minimap(t_game *game);
void			draw_map(t_game *game);
void			draw_map_fov(t_game *game, t_map_view *view);
void			draw_map_player(t_game *game, t_map_view *view);
void			draw_map_grid(t_game *game, t_map_view *view);
/*map_view_bonus.c*/
void			fill_image(t_img *img, int color);
t_vector		cell_to_px(t_map_view *view, t_vector position);
t_vector		get_impact_position(t_vector pos, t_vector dir, double dist);
t_cell_range	get_visible_cells(t_map_view *view, t_map *map);
int				map_colors(char c);
/*draw_bonus.c*/
void			put_pixel(t_img *img, int x, int y, int color);
void			draw_square(t_img *img, t_vector corner_px,
					int size, int color);
void			draw_column(t_game *game, t_column *col, int x);
void			draw_segment(t_img *img, t_vector start_px,
					t_vector end_px, int color);
/*raycast_bonus.c*/
void			init_ray(t_ray *ray, t_player *player, int screen_x);
void			find_wall(t_ray *ray, char **map_grid);
void			compute_wall_hit(t_ray *ray, t_player *player);
t_ray			cast_ray(t_game *game, int screen_x);
void			raycast_screen(t_game *game);
/*render_bonus.c*/
void			render_frame(t_game *game);
int				get_texel(t_img *texture, int x, int y);
void			init_column(t_column *col, t_ray *ray, t_game *game);

/*sprite_render_bonus.c*/
void			sort_sprites(t_game *game);
void			render_sprites(t_game *game);

/*sprite_render_utils_bonus.c*/
int				project_sprite(t_player *player, t_sprite *sprite,
					t_sprite_view *view);

// EXIT
/*cleanup_bonus.c*/
int				cleanup_game(t_game *game);
/*free_bonus.c*/
void			free_char_tab(char **tab);
void			free_scene(t_scene *scene);
/*game_exit_bonus.c*/
int				close_game(t_game *game);

// UTILS
/*utils_bonus.c*/
int				chartab_length(char **tab);
int				count_leading_spaces(char *line);
int				is_blank_line(char *line);
int				print_error(char *msg);
int				system_error(char *msg);
/*vector_bonus.c*/
t_vector		vec_new(double x, double y);
t_vector		vec_add(t_vector vector_a, t_vector vector_b);
t_vector		vec_subtract(t_vector vector_a, t_vector vector_b);
t_vector		vec_scale(t_vector vector, double factor);
t_vector		vec_divide(t_vector vector, double divisor);
/*vector_math_bonus.c*/
double			vec_length(t_vector vector);
t_vector		vec_perpendicular_right(t_vector vector);
t_vector		vec_rotate(t_vector vector, double angle);
t_vector		vec_normalize(t_vector vector);
/*time_bonus.c*/
double			get_time_seconds(void);
/*raycast_utils_bonus.c*/
t_vector		get_ray_dir(t_player *player, int screen_x);
t_vector		get_delta_dist(t_vector ray_dir);
t_point			get_player_cell(t_player *player);
void			init_step_and_side(t_ray *ray, t_vector position);

#endif