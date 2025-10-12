/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   random.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agruet <agruet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/12 14:08:39 by agruet            #+#    #+#             */
/*   Updated: 2025/10/12 13:38:15 by agruet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
