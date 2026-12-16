#include "editor_hooks.h"

#include <godot_cpp/classes/editor_interface.hpp>
#include <godot_cpp/classes/editor_plugin.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

Control *EditorHooks::get_editor_base_control(EditorInterface *p_editor_interface) {
	if (p_editor_interface == nullptr) {
		UtilityFunctions::push_warning("[LSG] EditorHooks could not resolve the editor interface; native editor UI remains active.");
		return nullptr;
	}
	Control *base_control = p_editor_interface->get_base_control();
	if (base_control == nullptr) {
		UtilityFunctions::push_warning("[LSG] EditorHooks could not resolve EditorInterface.get_base_control(); native editor UI remains active.");
	}
	return base_control;
}

EditorDock *EditorHooks::show_degraded_banner(EditorPlugin *p_plugin, const String &p_reason) {
	EditorDock *notice = memnew(EditorDock);
	notice->set_name("LSGDegradedNotice");
	notice->set_title("LSG shell degraded");
	notice->set_default_slot(EditorDock::DOCK_SLOT_BOTTOM);
	Label *message = memnew(Label);
	message->set_text("Native editor layout is active. " + p_reason);
	notice->add_child(message);
	if (p_plugin != nullptr) {
		p_plugin->add_dock(notice);
	} else {
		memdelete(notice);
		UtilityFunctions::push_warning("[LSG] Could not display degraded-mode notice; native editor UI remains active.");
		return nullptr;
	}
	UtilityFunctions::push_warning("[LSG] Shell degraded: " + p_reason);
	return notice;
}
