#include <godot_cpp/classes/editor_plugin.hpp>
#include <godot_cpp/godot.hpp>

#include "../lsg_core/lsg_actor.h"
#include "../lsg_core/lsg_touch_controls.h"

using namespace godot;

void lsg_shell_register_plugin();
void lsg_shell_unregister_plugin();
void lsg_level_register_plugin();
void lsg_level_unregister_plugin();

static void lsg_initialize(ModuleInitializationLevel p_level) {
	if (p_level == MODULE_INITIALIZATION_LEVEL_SCENE) {
		lsg_core_register_types();
		lsg_touch_controls_register_types();
	}
	if (p_level == MODULE_INITIALIZATION_LEVEL_EDITOR) {
		lsg_shell_register_plugin();
		lsg_level_register_plugin();
	}
}

static void lsg_terminate(ModuleInitializationLevel p_level) {
	if (p_level == MODULE_INITIALIZATION_LEVEL_EDITOR) {
		lsg_level_unregister_plugin();
		lsg_shell_unregister_plugin();
	}
}

extern "C" GDExtensionBool GDE_EXPORT lsg_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
	GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);
	init_obj.register_initializer(lsg_initialize);
	init_obj.register_terminator(lsg_terminate);
	init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);
	return init_obj.init();
}
