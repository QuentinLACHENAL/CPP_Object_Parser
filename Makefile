# ============================================================================ #
#                                    SCOP                                       #
# ============================================================================ #

NAME        := scop
BONUS_NAME  := scop_bonus
MUSIC_NAME  := scop_bonus_music
TEST_NAME   := scop_tests

# --- Toolchain ---------------------------------------------------------------
CXX         := c++
CC          := cc

# Strict flags for our C++ code.
CXXFLAGS    := -Wall -Wextra -Werror -std=c++17 -Iincludes -Isrcs -MMD -MP
CFLAGS      := -Iincludes -MMD -MP
LDFLAGS     := -lglfw -lGL
TEST_CXXFLAGS := -Wall -Wextra -Werror -std=c++17 -Isrcs

# Bonus = same code with -DBONUS unlocking extra visual behavior, plus the
# srcs/bonus tree. It remains under the subject's dependency restrictions.
BONUS_CXXFLAGS := $(CXXFLAGS) -DBONUS -Ivendor
BONUS_CFLAGS   := $(CFLAGS) -Ivendor
BONUS_LDFLAGS  := $(LDFLAGS)
MUSIC_CXXFLAGS := $(BONUS_CXXFLAGS) -DBONUS_MUSIC
MUSIC_CFLAGS   := $(BONUS_CFLAGS)
MUSIC_LDFLAGS  := $(LDFLAGS) -lpthread -lm

# --- Sources -----------------------------------------------------------------
OBJDIR       := obj
BONUS_OBJDIR := obj_bonus
MUSIC_OBJDIR := obj_bonus_music

# Mandatory: every .cpp EXCEPT the bonus-only tree.
CXX_SRCS       := $(shell find srcs -name '*.cpp' -not -path 'srcs/bonus/*')
C_SRCS         :=
# Compliant bonus: visual modules only. Audio is opt-in and isolated below.
BONUS_CXX_SRCS := $(shell find srcs -name '*.cpp' -not -path 'srcs/bonus/Audio.cpp')
BONUS_C_SRCS   :=
MUSIC_CXX_SRCS := $(BONUS_CXX_SRCS) srcs/bonus/Audio.cpp
MUSIC_C_SRCS   := vendor/miniaudio_impl.c

# CPU-only regression tests: no window or OpenGL context required.
TEST_SRCS      := tests/core_tests.cpp srcs/math/Mat4.cpp srcs/mesh/Mesh.cpp \
                  srcs/mesh/ObjParser.cpp

OBJS        := $(CXX_SRCS:%.cpp=$(OBJDIR)/%.o) $(C_SRCS:%.c=$(OBJDIR)/%.o)
BONUS_OBJS  := $(BONUS_CXX_SRCS:%.cpp=$(BONUS_OBJDIR)/%.o) \
               $(BONUS_C_SRCS:%.c=$(BONUS_OBJDIR)/%.o)
MUSIC_OBJS  := $(MUSIC_CXX_SRCS:%.cpp=$(MUSIC_OBJDIR)/%.o) \
               $(MUSIC_C_SRCS:%.c=$(MUSIC_OBJDIR)/%.o)
DEPS        := $(OBJS:.o=.d) $(BONUS_OBJS:.o=.d) $(MUSIC_OBJS:.o=.d)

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
ifeq ($(MUSIC),1)
bonus: bonus_music
else
bonus: $(BONUS_NAME)
endif

$(BONUS_NAME): $(BONUS_OBJS)
	$(CXX) $(BONUS_OBJS) $(BONUS_LDFLAGS) -o $(BONUS_NAME)

$(BONUS_OBJDIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(BONUS_CXXFLAGS) -c $< -o $@

$(BONUS_OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(BONUS_CFLAGS) -c $< -o $@

# Opt-in fun build. Separate objects prevent BONUS_MUSIC from ever leaking into
# the compliant `make bonus` binary.
bonus_music: $(MUSIC_NAME)

$(MUSIC_NAME): $(MUSIC_OBJS)
	$(CXX) $(MUSIC_OBJS) $(MUSIC_LDFLAGS) -o $(MUSIC_NAME)

$(MUSIC_OBJDIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(MUSIC_CXXFLAGS) -c $< -o $@

$(MUSIC_OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(MUSIC_CFLAGS) -c $< -o $@

# --- Tests -------------------------------------------------------------------
test: $(TEST_NAME)
	$(abspath $(TEST_NAME))

$(TEST_NAME): $(TEST_SRCS)
	$(CXX) $(TEST_CXXFLAGS) $(TEST_SRCS) -o $(TEST_NAME)

# --- Housekeeping ------------------------------------------------------------
clean:
	rm -rf $(OBJDIR) $(BONUS_OBJDIR) $(MUSIC_OBJDIR)

fclean: clean
	rm -f $(NAME) $(BONUS_NAME) $(MUSIC_NAME) $(TEST_NAME)

re: fclean all

-include $(DEPS)

.PHONY: all bonus bonus_music test clean fclean re
