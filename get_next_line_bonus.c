/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbiais-l <tbiais-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 10:26:33 by tbiais-l          #+#    #+#             */
/*   Updated: 2026/11/26 14:06:37 by tbiais-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
#include <stdio.h>

char	*ft_strjoin_and_free(char *s1, char *s2)
{
	char	*join;
	size_t	len1;
	size_t	len2;

	if (!s1 || !s2)
		return (NULL);
	len1 = 0;
	len2 = 0;
	while (s1[len1])
		len1++;
	while (s2[len2])
		len2++;
	join = malloc(sizeof(char) * (len1 + len2 + 1));
	if (!join)
		return (NULL);
	ft_strlcpy(join, s1, len1 + 1);
	ft_strlcpy(join + len1, s2, len2 + 1);
	free(s1);
	return (join);
}

char	*ft_substr(char *s, int start, int len)
{
	int		i;
	char	*substr;

	if (!s)
		return (NULL);
	if (start > ft_strlen(s))
		return (ft_strdup(""));
	if (len > ft_strlen(s) - start)
		len = ft_strlen(s) - start;
	substr = malloc(sizeof(char) * (len + 1));
	if (!substr)
		return (NULL);
	i = 0;
	while (i < len)
	{
		substr[i] = s[start];
		start++;
		i++;
	}
	substr[i] = '\0';
	return (substr);
}

char	*get_line(int fd, char *tab, char *line)
{
	ssize_t	size;
	char	*joined;

	while (!ft_strchr(tab, '\n'))
	{
		size = read(fd, line, BUFFER_SIZE);
		if (size < 0)
		{
			free(tab);
			return (NULL);
		}
		if (size == 0)
			break ;
		line[size] = '\0';
		joined = ft_strjoin_and_free(tab, line);
		if (!joined)
		{
			free(tab);
			return (NULL);
		}
		tab = joined;
	}
	return (tab);
}

static char	*split_line(char *tab, char **stack)
{
	int	line_len;

	line_len = 0;
	while (tab[line_len] && tab[line_len] != '\n')
		line_len++;
	if (tab[line_len] == '\n')
		line_len++;
	*stack = ft_substr(tab, line_len, ft_strlen(tab) - line_len);
	if (!*stack || !tab[0])
	{
		free(tab);
		free(*stack);
		*stack = NULL;
		return (NULL);
	}
	tab[line_len] = '\0';
	return (tab);
}

char	*get_next_line(int fd)
{
	static char	*stack[1024];
	char		*tab;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1024)
		return (NULL);
	if (!stack[fd])
	{
		stack[fd] = ft_strdup("");
		if (!stack[fd])
			return (NULL);
	}
	line = malloc(sizeof(char) * ((size_t) BUFFER_SIZE + 1));
	if (!line)
		return (NULL);
	tab = get_line(fd, stack[fd], line);
	free(line);
	stack[fd] = NULL;
	if (!tab)
		return (NULL);
	return (split_line(tab, &stack[fd]));
}

// #include <stdio.h>
// #include <bsd/string.h>

// void	test_ft_strlen(void)
// {
// 	char	str[] = "0123456789";

// 	printf("\nFT_STRLEN\n\nattendu : 10\nrenvoie :%d\n", ft_strlen(str));
// }

// void	test_ft_strlcpy(void)
// {
// 	char	dest[50] = "Hello, ";
// 	char	dest2[50] = "Hello, ";
// 	char	dest3[50] = "Hi\0Hi";
// 	char	dest4[50] = "Hi\0Hi";

// 	printf("\nFT_STRLCPY\n\nattendu : %ld\n", strlcpy(dest, "World!", 80));
// 	printf("str		: %s\n", dest);
// 	printf("renvoie : %ld\n", ft_strlcpy(dest2, "World!", 80));
// 	printf("str		: %s\n", dest2);
// 	printf("attendu : %ld\n", strlcpy(dest3, "Longtest", 80));
// 	printf("str		: %s\n", dest3);
// 	printf("renvoie : %ld\n", ft_strlcpy(dest4, "Longtest", 80));
// 	printf("str		: %s\n", dest4);
// }

// void	test_ft_strdup(void)
// {
// 	char	*str = "Hello, World!";
// 	char	*dup;

// 	dup = ft_strdup(str);
// 	if (dup != NULL)
// 	{
// 		printf("\nFT_STRDUP\n\nChaîne dupliquée : %s\n", dup);
// 		free(dup);
// 	}
// 	else
// 	{
// 		printf("\nFT_STRDUP\n\nÉchec de l'allocation mémoire.\n");
// 	}
// }

// void	test_ft_strchr(void)
// {
// 	char	*str = "Hello, World!\n42";
// 	int		c = '\n';
// 	char	*result;

// 	result = ft_strchr(str, c);
// 	if (result != NULL)
// 		printf("\nFT_STRCHR\n\n'%c' a été trouvé à : %p\n", c, result);
// 	else
// 		printf("\nFT_STRCHR\n\n'%c' n'a pas été trouvé.\n", c);
// }

// void	test_ft_strjoin_and_free(void)
// {
// 	char	*str;
// 	char	*str2 = "abcdefghijklmnopqrstuvwxyz";
// 	char	*str3 = "0123456789";

// 	printf("\nFT_STRJOIN_AND_FREE\n\n");
// 	str = malloc(sizeof(char) * (26 + 1));
// 	if (!str)
// 		printf("malloc str failed\n");
// 	ft_strlcpy(str, str2, 27);
// 	printf("attendu (str) :
// abcdefghijklmnopqrstuvwxyz\nrevoie (str) : %s\n", str);
// 	str = ft_strjoin_and_free(str, str3);
// 	printf("attendu :
// abcdefghijklmnopqrstuvwxyz0123456789\nrevoie : %s\n", str);
// 	free(str);
// }

// void	test_ft_substr(void)
// {
// 	char			*str = "Hello, World!";
// 	unsigned int	start = 7;
// 	size_t			len = 5;
// 	char			*substr;

// 	printf("\nFT_SUBSTR\n\n");
// 	substr = ft_substr(str, start, len);
// 	if (substr != NULL)
// 	{
// 		printf("attendu : World\nrenvoie : %s\n", substr);
// 		free(substr);
// 	}
// 	else
// 	{
// 		printf("failed malloc or invalid start position\n");
// 	}
// }

// void	test_get_line(void)
// {
// 	int		fd;
// 	char	*str;
// 	char	*vide;

// 	printf("\nGET_LINE\n\n");
// 	fd = open("test_get_line.txt", O_RDONLY);
// 	if (fd < 0)
// 		printf("erreur ouverture fichier");
// 	vide = malloc(sizeof(char) * 1);
// 	vide[0] = '\0';
// 	str = get_line(fd, vide);
// 	printf("retour : %s\n", str);
// 	free(str);
// 	close(fd);
// }

// void	test_get_next_line(void)
// {
// 	int		fd;
// 	char	*str;

// 	printf("\nGET_NEXT_LINE\n\n");
// 	fd = open("test_get_line.txt", O_RDONLY);
// 	if (fd < 0)
// 	{
// 		printf("erreur ouverture fichier\n");
// 		return ;
// 	}
// 	while ((str = get_next_line(fd)) != NULL)
// 	{
// 		printf("retour : %s", str);
// 		free(str);
// 	}
// 	close(fd);
// }

// int	main(void)
// {
// 	test_ft_strlen();
// 	test_ft_strlcpy();
// 	test_ft_strdup();
// 	test_ft_strchr();
// 	test_ft_strjoin_and_free();
// 	test_ft_substr();
// 	test_get_line();
// 	test_get_next_line();
// }
