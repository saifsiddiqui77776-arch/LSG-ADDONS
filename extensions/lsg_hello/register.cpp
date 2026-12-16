#include <godot_cpp/classes/editor_dock.hpp>
#include <godot_cpp/classes/editor_plugin.hpp>
#include <godot_cpp/classes/editor_plugin_registration.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/godot.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void lsg_shell_register_plugin();
void lsg_shell_unregister_plugin();
void lsg_level_register_plugin();
void lsg_level_unregister_plugin();

class LSGHelloPlugin : public EditorPlugin {
	GDCLASS(LSGHelloPlugin, EditorPlugin)

	EditorDock *dock = nullptr;

protected:
	static void _bind_methods() {}

public:
	void _enter_tree() override {
		dock = memnew(EditorDock);
		dock->set_title("LSG Hello");
		dock->set_default_slot(EditorDock::DOCK_SLOT_LEFT_UL);
		Label *label = memnew(Label);
		label->set_text("Hello from LSG ENGINE");
		dock->add_child(label);
		add_dock(dock);
		UtilityFunctions::print("[LSG] Hello dock added");
	}

	void _exit_tree() override {
		if (dock) {
			remove_dock(dock);
			memdelete(dock);
			dock = nullptr;
		}
	}
};

static void lsg_initialize(ModuleInitializationLevel p_level) {
	if (p_level == MODULE_INITIALIZATION_LEVEL_EDITOR) {
		lsg_shell_register_plugin();
		lsg_level_register_plugin();
		GDREGISTER_INTERNAL_CLASS(LSGHelloPlugin);
		EditorPlugins::add_by_type<LSGHelloPlugin>();
	}
}

static void lsg_terminate(ModuleInitializationLevel p_level) {
	if (p_level == MODULE_INITIALIZATION_LEVEL_EDITOR) {
		lsg_level_unregister_plugin();
		lsg_shell_unregister_plugin();
		EditorPlugins::remove_by_type<LSGHelloPlugin>();
	}
}

extern "C" GDExtensionBool GDE_EXPORT lsg_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
	GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);
	init_obj.register_initializer(lsg_initialize);
	init_obj.register_terminator(lsg_terminate);
	init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);
	return init_obj.init();
}
