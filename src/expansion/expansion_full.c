/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_full.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 10:00:00 by amweyer           #+#    #+#             */
/*   Updated: 2025/10/30 16:17:03 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*expansion_full(t_token *token_chain, t_minishell *ms)
{
	t_token	*step1_result;
	t_token	*step2_result;
	t_token	*step3_result;

	if (!token_chain)
		return (NULL);
	step1_result = expansion_parameter(token_chain, ms);
	if (!step1_result)
		return (NULL);
	step2_result = expansion_word_split(step1_result);
	token_chain_free(step1_result);
	if (!step2_result)
		return (NULL);
	step3_result = expansion_pathname(step2_result);
	token_chain_free(step2_result);
	if (!step3_result)
		return (NULL);
	if (!expansion_quote_removal(step3_result))
		return (token_chain_free(step3_result), NULL);
	return (step3_result);
}

// // int	main(int argc, char **argv)
// int main(void)
// {
// 	t_token	*tokc;
// 	t_token	*tokc2;
// 	t_token	*arg_lst;
// 	t_token	*newlist3;
//     t_strvect env;
// 	char	*str;
// 	char	*str2;

// 	arg_lst = NULL;
// 	newlist3 = NULL;
//     env.last_status=42;
//     // (void)argc;
//     // str = argv[1];
//     // str2 = argv[2];
// 	str = "\"t\"\'df\"*/";
//     // str = "\"\"''echo hola\"\"'''' que\"\"'' tal\"\"''";

// 	// str2 = "\"a\"\'\"ldfs\"\'\"\"";
// 	str2 = "a";
// 	tokc = token_create(str, ft_strlen(str));
// 	tokc2 = token_create(str2, ft_strlen(str2));
// 	if (token_chain_add(&arg_lst, tokc) < 0)
// 		return (1);
// 	if (token_chain_add(&arg_lst, tokc2) < 0)
// 		return (1);
// 	printf("INPUT: %s   %s\n", str, str2);
// 	newlist3 = expansion_full(&arg_lst, &env);
// 	if (!newlist3)
// 		printf("error expansion_full");
// 	printf("------ FINAL RESULT -------\n");
// 	token_chain_display(newlist3);
// 	token_chain_free(arg_lst);
// 	token_chain_free(newlist3);
// 	token_free(&tokc);
// 	token_free(&tokc2);
// 	return (0);
// }
