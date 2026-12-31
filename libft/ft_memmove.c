/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz < emunoz@student.42urduliz.com >    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/11/29 16:50:45 by emunoz            #+#    #+#             */
/*   Updated: 2024/10/03 19:07:08 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dest, const void *src, size_t len)
{
	char		*dst;
	const char	*str;

	dst = (char *)dest;
	str = (const char *)src;
	if (dest == 0 && src == 0)
		return (0);
	if (dst > str)
	{
		while (len-- > 0)
			dst[len] = str[len];
	}
	else
		ft_memcpy(dst, src, len);
	return (dst);
}
