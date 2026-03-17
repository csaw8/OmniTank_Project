#include "physics/sandbox_kernel.h"
#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

// 初始化你的模块
void initialize_omnitank_module(ModuleInitializationLevel p_level) {
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }
    // 注册我们刚才写的 SandboxKernel 类
    ClassDB::register_class<SandboxKernel>();
}

// 卸载你的模块
void uninitialize_omnitank_module(ModuleInitializationLevel p_level) {
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }
}

// 这是 C++ 编译出的动态库的唯一官方入口点
extern "C" {
GDExtensionBool GDE_EXPORT omnitank_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
    godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

    init_obj.register_initializer(initialize_omnitank_module);
    init_obj.register_terminator(uninitialize_omnitank_module);
    init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

    return init_obj.init();
}
}