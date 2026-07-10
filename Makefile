# ============================================================================ #
#                                    SCOP                                       #
# ============================================================================ #

NAME        := scop
BONUS_NAME  := scop_bonus

# --- Toolchain ---------------------------------------------------------------
CXX         := c++
CC          := cc

# Strict flags for OUR code (C++). glad (vendored C) is built separately with
# relaxed flags: generated third-party code, not held to our norm.
CXXFLAGS    := -Wall -Wextra -Werror -std=c++17 -Iincludes -Isrcs -MMD -MP
CFLAGS      := -Iincludes -MMD -MP
LDFLAGS     := -lglfw -lGL -ldl

# Bonus = same code with -DBONUS unlocking extra behavior, plus the srcs/bonus
# tree. Built into a SEPARATE binary and object dir so the mandatory build is
# byte-for-byte unaffected.
BONUS_CXXFLAGS := $(CXXFLAGS) -DBONUS
BONUS_CFLAGS   := $(CFLAGS)
BONUS_LDFLAGS  := $(LDFLAGS)

# --- Sources -----------------------------------------------------------------
OBJDIR       := obj
BONUS_OBJDIR := obj_bonus

# Mandatory: every .cpp EXCEPT the bonus-only tree.
CXX_SRCS       := $(shell find srcs -name '*.cpp' -not -path 'srcs/bonus/*')
C_SRCS         := vendor/glad.c
# Bonus: all .cpp (incl. srcs/bonus).
BONUS_CXX_SRCS := $(shell find srcs -name '*.cpp')
BONUS_C_SRCS   := vendor/glad.c

OBJS        := $(CXX_SRCS:%.cpp=$(OBJDIR)/%.o) $(C_SRCS:%.c=$(OBJDIR)/%.o)
BONUS_OBJS  := $(BONUS_CXX_SRCS:%.cpp=$(BONUS_OBJDIR)/%.o) \
               $(BONUS_C_SRCS:%.c=$(BONUS_OBJDIR)/%.o)
DEPS        := $(OBJS:.o=.d) $(BONUS_OBJS:.o=.d)

# --- Mandatory rules ---------------------------------------------------------
all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(OBJS) $(LDFLAGS) -o $(NAME)

$(OBJDIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# --- Bonus rules -------------------------------------------------------------
bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJS)
	$(CXX) $(BONUS_OBJS) $(BONUS_LDFLAGS) -o $(BONUS_NAME)

$(BONUS_OBJDIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(BONUS_CXXFLAGS) -c $< -o $@

$(BONUS_OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(BONUS_CFLAGS) -c $< -o $@

# --- Housekeeping ------------------------------------------------------------
clean:
	rm -rf $(OBJDIR) $(BONUS_OBJDIR)

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

-include $(DEPS)

.PHONY: all bonus clean fclean re
