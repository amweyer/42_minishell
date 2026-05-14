# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: amweyer <amweyer@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/06 10:02:09 by cybourge          #+#    #+#              #
#    Updated: 2025/11/26 11:51:28 by amweyer          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
C_FLAGS = -Wall -Wextra -Werror -MMD -g

SRC_FILES = minishell.c 

TOK_SRC_FILES = token_chain_add.c \
token_chain_display.c \
token_chain_free.c \
token_chain_next.c \
token_chain_peek.c \
token_chain_size.c \
token_copy.c \
token_create_and_add.c \
token_create_and_add_end.c \
token_create.c \
token_display.c \
token_free.c \
token_get_type.c \
tokenize_get_token.c \
tokenize_operator_end.c \
tokenize.c

PRS_SRC_FILES = parse_exec.c \
parse_redirs.c \
parse_subshell.c \
parse_tree.c

EXP_SRC_FILES = expansion_parameter_token.c \
expansion_pathname_token.c \
pattern_check_match.c \
pattern_match_entry.c \
quote_expand_single.c \
wildcard_is_present.c \
wildcard_match.c \
expansion_full.c \
expansion_parameter.c \
expansion_pathname.c \
expansion_quote_removal.c \
expansion_word_split.c \
expansion_word_split_token.c \
append_expansion_to_result.c \
append_substr_to_result.c \
get_expansion_var.c \
here_doc/get_next_line_bonus.c \
here_doc/get_next_line_utils_bonus.c \
here_doc/expansion_heredoc.c \
ctx_free.c \
ctx_init.c \
dollar_exp_double_quote.c \
dollar_exp_literal.c \
dollar_exp_single_quote.c \
dollar_exp_utils.c \
dollar_exp_variable.c \
expansion_filename.c \
expansion_quote_removal_token.c \
process_dollar.c \
quote_expand_double.c \
quote_expand_none.c \
quote_expand_variables.c \
sort_token_chain.c

EXE_SRC_FILES = builtin_cd.c \
builtin_echo.c \
builtin_env.c \
builtin_exit.c \
builtin_export.c \
builtin_pwd.c \
builtin_unset.c \
env_get.c \
env_set.c \
env_unset.c \
exec_create.c \
exec_execute.c \
exec_free.c \
exec_get_args.c \
exec_get_path.c \
exec_simple_expand.c \
signal_settings.c \
std_fds.c \
cmd_tree_display.c \
cmd_tree_execute.c \
cmd_tree_free.c \
cmd_tree_full_display.c \
cmd_tree_simple_expand.c \
minishell_execute.c \
minishell_expand.c \
minishell_init.c \
minishell_loop.c \
minishell_parse.c \
minishell_tokenize.c \
node_and_execute.c \
node_create.c \
node_free.c \
node_or_execute.c \
node_pipe_execute.c \
node_subshell_execute.c \
redir_add.c \
redir_create.c \
redir_execute.c \
redir_free.c \
redir_heredoc_create.c \
redir_heredoc_execute.c \
redir_input_create.c \
redir_output_create.c \
cmd_tree_create.c \
exec_execute_singleton.c \
exec_execute_builtin.c \
exec_simple_cmd.c

UTL_SRC_FILES = array_copy.c \
array_free_ele.c \
array_len.c \
err_msg.c \
err_msg_line.c \
err_syntax.c \
exit_free.c \
free_str_array.c \
ft_atoi.c \
ft_calloc.c \
ft_conc.c \
ft_isalnum.c \
ft_itoa.c \
ft_memcpy.c \
ft_memset.c \
ft_rand.c \
ft_split.c \
ft_strchr.c \
ft_strcmp.c \
ft_strdup.c \
ft_strjoin_free.c \
ft_strjoin.c \
ft_strlcat.c \
ft_strlcpy.c \
ft_strlen.c \
ft_strncmp.c \
ft_strrchr.c \
ft_substr.c \
is_alnum.c \
is_alpha.c \
is_cmd_infix.c \
is_digit.c \
is_in.c \
is_number.c \
is_operator.c \
is_redirection.c \
is_valid_env_name.c \
is_valid_infix.c \
is_valid_prefix.c \
get_temp_file.c \
get_substring.c \
get_env_entry.c \
ms_readline.c \
strtab_alloc.c \
strtab_cpy.c \
strvect_add.c \
strvect_alloc.c \
strvect_create.c \
strvect_display.c \
strvect_free.c \
strvect_rem.c \
print_indent.c \
print_redir.c \
type_display.c \
is_ws_line.c \
is_builtin.c

TOK_SRC_FILES_PATH = $(addprefix tokenization/, $(TOK_SRC_FILES))
PRS_SRC_FILES_PATH = $(addprefix parsing/, $(PRS_SRC_FILES))
EXP_SRC_FILES_PATH = $(addprefix expansion/, $(EXP_SRC_FILES))
EXE_SRC_FILES_PATH = $(addprefix execution/, $(EXE_SRC_FILES))
UTL_SRC_FILES_PATH = $(addprefix utils/, $(UTL_SRC_FILES))

SRC_FILES += $(TOK_SRC_FILES_PATH) 
SRC_FILES += $(PRS_SRC_FILES_PATH)
SRC_FILES += $(EXP_SRC_FILES_PATH)
SRC_FILES += $(EXE_SRC_FILES_PATH)
SRC_FILES += $(UTL_SRC_FILES_PATH)

OBJ_FILES = ${SRC_FILES:.c=.o}
DEP_FILES = ${SRC_FILES:.c=.d}
OBJ_DIR = obj/
SRC_DIR = src/
DEP_DIR = ${OBJ_DIR}
INC_DIR = inc/

LIBFT_PATH = $(addprefix $(LIBFT_DIR), $(LIBFT))

SRCS = $(addprefix $(SRC_DIR), $(SRC_FILES))
OBJS = $(addprefix $(OBJ_DIR), $(OBJ_FILES))
DEPS = $(addprefix $(DEP_DIR), $(DEP_FILES))


NAME = minishell

all: $(NAME)

bonus: all

$(OBJ_DIR)%.o: $(SRC_DIR)%.c
	mkdir -p $(dir $@)
	$(CC) $(C_FLAGS) -o $@ -c $< -I$(INC_DIR)

$(NAME): $(OBJS)
	$(CC) $(C_FLAGS) $(OBJS) -o $@ -lreadline

clean:
	rm -rf $(OBJ_DIR)
	rm -rf $(DEP_DIR)

fclean: clean
	rm -f $(NAME)

re: 
	make fclean 
	make all

exec: $(NAME)
	valgrind --leak-check=full --show-leak-kinds=all --suppressions=readline.supp --track-fds=yes ./minishell

-include $(DEPS)

.PHONY: all clean fclean re bonus

# {
#    ignore_libreadline_leaks
#    Memcheck:Leak
#    ...
#    obj:*/libreadline.so.*
# }
