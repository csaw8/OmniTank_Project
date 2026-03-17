#!/usr/bin/env python
import os

env = Environment()

# 1. 环境配置：UTF-8, C++17, 指针修正
env.Append(CXXFLAGS=['/utf-8', '/std:c++17', '/vmg'])

# 2. 头文件路径 (告诉编译器去哪看说明书)
env.Append(CPPPATH=[
    'cpp_engine/include',
    'cpp_engine/godot-cpp/include',
    'cpp_engine/godot-cpp/gen/include',
    'cpp_engine/godot-cpp/gdextension' 
])

# 3. 库文件路径 (告诉链接器去哪找零件实体)
env.Append(LIBPATH=['cpp_engine/godot-cpp/bin'])

# 4. 指定要链接的库名字
# 注意：名字要和你在第一步生成的 .lib 文件对上，不需要加 .lib 后缀
env.Append(LIBS=['libgodot-cpp.windows.template_debug.x86_64'])

# 5. 收集代码
sources = Glob('cpp_engine/src/**/*.cpp')

# 6. 生成 DLL
env.SharedLibrary(target='godot_project/bin/libomnitank', source=sources)