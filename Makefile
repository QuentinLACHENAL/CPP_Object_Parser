NAME       := scop
BONUS_NAME := scop_bonus

CXX        := c++
CXXFLAGS   := -Wall -Wextra -Werror -std=c++17 -Isrcs -MMD -MP
LDLIBS     := -lglfw -lGL

SRCS       := srcs/main.cpp \
              srcs/App.cpp \
              srcs/math/Mat4.cpp \
              srcs/mesh/Mesh.cpp \
              srcs/mesh/ObjParser.cpp \
              srcs/render/Camera.cpp \
              srcs/render/Renderer.cpp \
              srcs/render/Shader.cpp \
              srcs/render/Texture.cpp \
              srcs/render/Window.cpp
BONUS_SRCS := $(SRCS) \
              srcs/bonus/Background.cpp \
              srcs/bonus/Hud.cpp

OBJS       := $(SRCS:%.cpp=obj/%.o)
BONUS_OBJS := $(BONUS_SRCS:%.cpp=obj_bonus/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(OBJS) $(LDLIBS) -o $@

obj/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# the bonus is the same program built with -DBONUS, plus the srcs/bonus modules
bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJS)
	$(CXX) $(BONUS_OBJS) $(LDLIBS) -o $@

obj_bonus/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -DBONUS -Ivendor -c $< -o $@

# check the build dependencies, install them if missing (Debian/Ubuntu)
deps:
	@pkg-config --exists glfw3 gl 2>/dev/null && echo "dependencies: ok" || \
		{ sudo apt-get update && sudo apt-get install -y g++ make pkg-config libglfw3-dev libgl1-mesa-dev; }

clean:
	rm -rf obj obj_bonus

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

-include $(OBJS:.o=.d) $(BONUS_OBJS:.o=.d)

.PHONY: all bonus deps clean fclean re
