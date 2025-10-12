/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   table.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agruet <agruet@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/12 14:12:11 by agruet            #+#    #+#             */
/*   Updated: 2025/10/12 13:38:15 by agruet           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/game_of_life.h"

t_cell	*new_cell(int x, int y)
{
	t_cell	*new_cell;

	new_cell = malloc(sizeof(t_cell));
	if (!new_cell)
		return (NULL);
	new_cell->state = 1;
	new_cell->x = x;
	new_cell->y = y;
	return (new_cell);
}

int	insert_tab(t_cell *new_cell, t_cell ***tab, int *tab_size, int *maximum_size)
{
	int	contains = 0;

	if (!new_cell)
		return (0);
	if (*tab && *tab_size > 0)
		contains = tab_contains_double(*tab, new_cell, *tab_size);
	if (contains == 0)
		(*tab_size)++;
	if (*tab_size > *maximum_size)
	{
		*maximum_size += 10;
		*tab = realloc(*tab, sizeof(t_cell *) * *maximum_size);
		if (!*tab)
			return (0);
	}
	if (contains == 0 && *tab_size > 0)
		(*tab)[(*tab_size) - 1] = new_cell;
	else
		free(new_cell);
	return (1);
}
