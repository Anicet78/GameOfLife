#include "../headers/game_of_life.h"

void	generate_random(t_cell ***tab, int *tab_size, int *maximum_size)
{
	int	x = -15;
	int	y = -38;
	int	random;

	srand(time(NULL));
	while (y <= 82)
	{
		x = -15;
		while (x <= 105)
		{
			random = rand() % 6;
			if (random == 0)
			{
				if (!insert_tab(new_cell(x, y), tab, tab_size, maximum_size))
					return ;
			}
			x++;
		}
		y++;
	}
}
