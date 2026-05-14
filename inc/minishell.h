/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 09:46:18 by cybourge          #+#    #+#             */
/*   Updated: 2025/11/26 11:50:29 by amweyer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <dirent.h>
# include <errno.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

/*
MINISHELL SYNATX:

metacharacter := Belongs to the sets :
					SET1 = {|,&,;,(,),<,>}
					+
					SET2 = {space, tab, newline}

word := Any sequence of characters seperated by unquoted metacharacters

operators := Belongs to the set : {|, ||, &&, >, >>, <, <<, (, )}

token_chain :	Cut the string using unquoted metacharacters as seperators
				Keep the ones from the first set and consolidate them
				into operators if possible.
				Quotes : if we find a " or a ', we simply move forward
				until we find the matching " or ' resp.
				If there are no matching quote we return the resulting word.
				Syntax errors will be done while parsing.
				Thus the token_chain is a sequence of words, operators.

#MINISHELL BNF GRAMMAR:

Copy and Pasted from : https://cmdse.github.io/pages/appendix/bash-grammar.html
Edited to better match minishell's subject requirement.

<WORD> := Sequence of characters seperated by unquoted metacharacters.

<REDIRECTION> ::=  '>' <WORD>
				|  '<' <WORD>
				|  '>>' <WORD>
				|  '<<' <WORD>

<SIMPLE-COMMAND-ELEMENT> ::= <WORD>
							|  <REDIRECTION>

<REDIRECTION-LIST> ::= <REDIRECTION>
					|  <REDIRECTION-LIST> <REDIRECTION>

<SIMPLE-COMMAND> ::=  <SIMPLE-COMMAND-ELEMENT>
					|  <SIMPLE-COMMAND> <SIMPLE-COMMAND-ELEMENT>


<COMMAND> ::=  <SIMPLE-COMMAND>
			|  <SUBSHELL>
			|  <SUBSHELL> <REDIRECTION-LIST>
			|  <LIST>

<SUBSHELL> ::=  '(' <LIST> ')'

<LIST> ::=    <LIST> '&&' <LIST>
			|  <LIST> '||' <LIST>
			|  <PIPELINE>

<PIPELINE> ::= 	<PIPELINE> '|' <PIPELINE>
			|	<COMMAND>
*/

# define META_OP "|&()<>"
# define META_WS " \t\n"
# define META_AMBIGUOUS "|&()<>;$"

# define SINGLE_QUOTE '\''
# define DOUBLE_QUOTE '\"'
# define QUOTES "\'\""
# define WILDCARD '*'

# define OP_PIPE_STR "|"
# define OP_OR_STR "||"
# define OP_AND_STR "&&"
# define OP_GRT_STR ">"
# define OP_LSR_STR "<"
# define OP_DOUBLE_GRT_STR ">>"
# define OP_DOUBLE_LSR_STR "<<"
# define OP_OPEN_PAREN_STR "("
# define OP_CLOSE_PAREN_STR ")"

# define OP_PIPE_CHAR '|'
# define OP_AND_CHAR '&'
# define OP_GRT_CHAR '>'
# define OP_LSR_CHAR '<'
# define OP_OPEN_PAREN_CHAR '('
# define OP_CLOSE_PAREN_CHAR ')'

# define PATH_ENTRY "PATH="

extern volatile sig_atomic_t	g_ret_code;

typedef enum e_type
{
	INVALID = 0,
	END,
	OP_PIPE,
	OP_OR,
	OP_AND,
	OP_GRT,
	OP_LSR,
	OP_DOUBLE_GRT,
	OP_DOUBLE_LSR,
	OP_OPEN_PAREN,
	OP_CLOSE_PAREN,
	WORD
}								t_type;

typedef struct s_token
{
	char						*raw;
	t_type						type;
	struct s_token				*next;
}								t_token;

typedef enum e_cmd_type
{
	INVALID_CMD = 0,
	PIPE_CMD,
	AND_CMD,
	OR_CMD,
	SSHELL_CMD,
	EXEC_CMD,
	RDR_CMD,
	HD_CMD
}								t_cmd_type;

typedef enum e_options
{
	BAD = 0,
	SAVE,
	RESTORE
}								t_options;

typedef enum e_signal_settings
{
	BASE = 1,
	HEREDOC,
	EXEC
}								t_signal_setting;

typedef struct s_touple
{
	int							lbp;
	int							rbp;
}								t_touple;

typedef struct s_cmd_tree
{
	t_cmd_type					type;
}								t_cmd_tree;

typedef struct s_bin_node
{
	t_cmd_type					type;
	t_cmd_tree					*l;
	t_cmd_tree					*r;
}								t_node;

typedef struct s_exec
{
	t_cmd_type					type;
	t_token						*arg_lst;
	t_token						*exp_arg_lst;
	char						**args;
	char						*name;
	char						*path;
	t_cmd_tree					*rdr_lst;
}								t_exec;

typedef struct s_redir
{
	t_cmd_type					type;
	int							fd;
	int							mode;
	int							perm;
	char						*filename;
	int							hd_fd;
	int							hd_efd;
	struct s_redir				*next;
}								t_redir;

typedef struct s_strvect
{
	char						**array;
	unsigned int				size;
	unsigned int				capacity;
}								t_strvect;

typedef struct s_minishell
{
	int							last_status;
	t_strvect					*env;
	t_cmd_tree					*tree;
	t_token						*tokc;
}								t_minishell;

typedef struct s_exp_ctx
{
	int							i;
	int							start;
	char						*result;
	char						*str;
	t_minishell					*ms;

}								t_exp_ctx;

// Tokenization Functions:
int								token_chain_add(t_token **tok_lst,
									t_token *token);
void							token_display(t_token *token);
void							token_chain_free(t_token *token);
t_token							*token_chain_next(t_token **token_chain);
t_token							*token_chain_peek(t_token *token_chain);
int								token_chain_size(t_token *token);
t_token							*token_copy(t_token *original);
bool							token_create_and_add(char *start, int length,
									t_token **tok_lst);
bool							token_create_and_add_end(t_token **tok_lst);
t_token							*token_create(char *start, int length);
void							token_chain_display(t_token *token);
void							token_free(t_token **tok);
t_type							token_get_type(t_token *token);
t_token							*tokenize_get_token(char *line, int *i,
									char *ops, char *wsp);
int								tokenize_operator_end(int i, char *line);
t_token							*tokenize(char *line, char *operators,
									char *whitespace);

// Parsing Functions:
t_cmd_tree						*parse_exec(t_token **token_chain);
t_cmd_tree						*parse_redirs(t_token **token_chain);
t_cmd_tree						*parse_subshell(t_token **token_chain,
									int min_bp);
t_cmd_tree						*parse_tree(t_token **token_chain, int min_bp);

// Expansion Functions:
//	get_next_line helpers (here-doc expansion)
char							*get_next_line(int fd);
char							*ft_strjoin_gnl(char *s1, char const *s2);
char							*ft_extract_line(char *stack);
void							free_gnl(void);
int								expansion_heredoc(t_redir *hd, t_minishell *ms);
//	main expansion functions
t_token							*expansion_full(t_token *token_chain,
									t_minishell *ms);
t_token							*expansion_parameter(t_token *token_chain,
									t_minishell *ms);
t_token							*expansion_parameter_token(t_token *token,
									t_minishell *ms);
t_token							*expansion_word_split(t_token *token_chain);
t_token							*expansion_word_split_token(t_token *token,
									t_token **new_list);
t_token							*expansion_pathname(t_token *token_chain);
t_token							*expansion_pathname_token(t_token *token,
									t_token **new_list);
bool							expansion_quote_removal(t_token *token_chain);
char							*expansion_quote_removal_token(const char *str);
int								expansion_filename(t_redir *rdr_lst,
									t_minishell *ms);
char							*quote_expand_double(char *str, t_minishell *ms,
									int *consumed);
char							*quote_expand_single(char *str, int *consumed);
char							*quote_expand_none(char *str, t_minishell *ms,
									int *consumed);
int								quote_expand_variables(t_exp_ctx *exp);
bool							wildcard_match(const char *text,
									const char *pattern);
bool							wildcard_is_present(const char *str);
bool							pattern_match_entry(t_token *token,
									t_token **new_list, struct dirent *entry);
char							*pattern_check_match(struct dirent *entry,
									t_token *token, const char *pattern,
									bool is_directory);
char							*env_get(const char *name, t_strvect *env);
char							*get_expansion_var(char *str, int *i,
									t_minishell *ms);
void							append_substr_to_result(char **result, char *s,
									int start, int len);
void							append_expansion_to_result(char **result,
									char *str, int *i, t_minishell *ms);
int								dollar_exp_process(t_exp_ctx *exp);
int								dollar_exp_handle_literal(t_exp_ctx *exp);
int								dollar_exp_handle_variable(t_exp_ctx *exp);
int								dollar_exp_handle_single_quote(t_exp_ctx *exp);
int								dollar_exp_handle_double_quote(t_exp_ctx *exp);
int								dollar_exp_append_pending_seg(t_exp_ctx *exp);
t_exp_ctx						*ctx_init(int i, char *str, char *result,
									t_minishell *ms);
void							ctx_free(t_exp_ctx *exp);

// Execution Functions:
void							redir_free(t_cmd_tree *tree);
void							exec_free(t_cmd_tree *tree);
void							node_free(t_cmd_tree *tree);
void							cmd_tree_free(t_cmd_tree *tree);
t_cmd_tree						*cmd_tree_create(t_token *token_chain);
t_cmd_tree						*exec_create(t_token *arg_lst,
									t_cmd_tree *rdr_lst);
t_cmd_tree						*node_create(t_cmd_type typ, t_cmd_tree *l,
									t_cmd_tree *r);
int								redir_add(t_redir **rdr_lst, t_token *type,
									t_token *file);
t_cmd_tree						*redir_create(t_type type, t_token *redir_word);
t_cmd_tree						*redir_heredoc_create(t_token *delimiter);
t_cmd_tree						*redir_output_create(t_type type,
									t_token *file_token);
t_cmd_tree						*redir_input_create(t_token *file_token);
void							print_indent(int depth, int pipe_aff[],
									char *msg);
void							print_redir(t_redir *rdr);
bool							is_cmd_infix(t_cmd_type type);
void							cmd_tree_full_display(t_cmd_tree *tree,
									int depth, int pipe_aff[]);
int								get_temp_file(int *read_fd, int *write_fd);
void							cmd_tree_display(t_cmd_tree *tree);
int								cmd_tree_simple_expand(t_cmd_tree *tree,
									t_minishell *ms);
int								exec_simple_expand(t_exec *tree,
									t_minishell *ms);
char							**exec_get_args(t_token *arg_lst);
char							*exec_get_path(char *command, char **env);
int								cmd_tree_execute(t_cmd_tree *tree,
									t_strvect *env);
int								node_pipe_execute(t_node *p, t_strvect *env);
int								node_and_execute(t_node *cmd, t_strvect *env);
int								node_or_execute(t_node *cmd, t_strvect *env);
int								node_subshell_execute(t_node *ss,
									t_strvect *env);
int								exec_execute(t_exec *cmd, t_strvect *env);
void							exec_simple_cmd(t_exec *cmd, char **env);
int								exec_execute_builtin(t_exec *cmd,
									t_strvect *env);
int								exec_execute_singleton(t_exec *cmd,
									t_strvect *env);
int								redir_execute(t_redir *rdr_lst, t_strvect *env);
int								redir_heredoc_execute(t_redir *hd,
									t_strvect *env);
int								builtin_echo(t_exec *cmd);
int								builtin_cd(t_exec *cmd, t_strvect *env);
int								builtin_pwd(t_strvect *env);
int								builtin_export(t_exec *cmd, t_strvect *env);
int								builtin_unset(t_exec *cmd, t_strvect *env);
int								builtin_env(t_strvect *env);
int								builtin_exit(t_exec *cmd);
char							*env_get(const char *name, t_strvect *env);
int								env_set(const char *name, const char *value,
									int overwrite, t_strvect *env);
int								env_unset(const char *name, t_strvect *env);
char							*get_env_entry(const char *name,
									const char *value);
void							signal_settings(t_signal_setting mode);
int								minishell_init(t_minishell *ms, char **env);
int								minishell_tokenize(t_minishell *ms, char *line);
int								minishell_parse(t_minishell *ms);
int								minishell_expand(t_minishell *ms);
int								minishell_execute(t_minishell *ms);
int								minishell_loop(t_minishell *ms, char *line);

// Utils Functions:
int								std_fds(t_options opt);
unsigned int					ft_rand(int seed);
int								ft_rand_init(void);
void							*ft_memset(void *s, int c, size_t n);
int								ft_strcmp(const char *str1, const char *str2);
int								ft_strncmp(const char *s1, const char *s2,
									size_t n);
void							*ft_memcpy(void *dst, const void *src,
									size_t n);
char							*ft_strdup(const char *s);
char							*ft_conc(char *a, char *b);
char							**ft_split(char const *s1, char c);
size_t							ft_strlcpy(char *dst, const char *src,
									size_t n);
size_t							ft_strlen(const char *str);
char							*ft_strjoin(char const *s1, char const *s2);
char							*ft_strrchr(const char *s, int c);
void							*ft_calloc(size_t nmemb, size_t size);
size_t							ft_strlcat(char *dst, const char *src,
									size_t size);
int								ft_isalnum(int c);
char							*ft_itoa(int n);
int								ft_strncmp(const char *s1, const char *s2,
									size_t n);
char							*ft_substr(char const *s, unsigned int start,
									size_t len);
char							*ft_strchr(const char *s, int c);
int								ft_atoi(const char *nptr);
bool							is_in(char c, char *set);
char							*get_substring(char *string, int length);
bool							is_valid_prefix(const t_token *token);
bool							is_valid_infix(const t_token *token);
bool							is_operator(const t_token *token);
bool							is_alpha(int c);
bool							is_alnum(int c);
bool							is_digit(int c);
bool							is_number(char *str);
bool							is_redirection(t_token *token);
bool							is_valid_env_name(const char *name);
bool							is_ws_line(const char *line);
bool							is_builtin(t_exec *cmd);
char							*ft_strjoin_free(char *s1, char *s2);
char							**ft_split(char const *s1, char c);
char							*ms_readline(char *prompt, t_minishell *ms);
void							free_str_array(char **arr);
int								ft_arrlen(char **array);
int								array_copy(char **dest, char **src);
void							array_free_ele(char **tab, int size);
int								array_len(char **array);
void							err_syntax(char *msg);
void							err_msg(char *str);
void							err_msg_line(char *msg1, char *msg2,
									char *msg3);
void							type_display(t_type type);
t_strvect						*strvect_alloc(unsigned int total_size);
void							strvect_free(t_strvect **strvect);
t_strvect						*strvect_create(char **tab,
									unsigned int tab_size);
int								strvect_add(t_strvect *strvect, char *string);
void							strvect_rem(t_strvect *strvect, char *string);
void							strvect_display(t_strvect *strvect);
char							**strtab_alloc(unsigned int size);
void							strtab_cpy(char **dest, char **src,
									unsigned int s_len);
void							exit_free(t_cmd_tree *tree, t_strvect *env,
									int code);
int								sort_token_chain(t_token **token_chain);

#endif