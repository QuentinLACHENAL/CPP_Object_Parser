# ============================================================================ #
#                                    SCOP                                       #
# ============================================================================ #

NAME        := scop

# --- Toolchain ---------------------------------------------------------------
CXX         := c++
CC          := cc

# Strict flags for OUR code (C++). glad (vendored C) is built separately with
# relaxed flags: generated third-party code, not held to our norm.
CXXFLAGS    := -Wall -Wextra -Werror -std=c++17 -Iincludes -Isrcs -MMD -MP
CFLAGS      := -Iincludes -MMD -MP
LDFLAGS     := -lglfw -lGL -ldl

# --- Sources -----------------------------------------------------------------
OBJDIR      := obj

CXX_SRCS    := $(shell find srcs -name '*.cpp')
C_SRCS      := vendor/glad.c

OBJS        := $(CXX_SRCS:%.cpp=$(OBJDIR)/%.o) $(C_SRCS:%.c=$(OBJDIR)/%.o)
DEPS        := $(OBJS:.o=.d)

# --- Rules -------------------------------------------------------------------
all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(OBJS) $(LDFLAGS) -o $(NAME)

$(OBJDIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# --- Housekeeping ------------------------------------------------------------
clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re
