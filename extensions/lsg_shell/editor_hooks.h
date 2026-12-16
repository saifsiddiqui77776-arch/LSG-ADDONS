#ifndef LSG_EDITOR_HOOKS_H
#define LSG_EDITOR_HOOKS_H

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/editor_dock.hpp>
#include <godot_cpp/classes/editor_plugin.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

class EditorInterface;
class EditorHooks {
public:
	static Control *get_editor_base_control(EditorInterface *p_editor_interface);
	static EditorDock *show_degraded_banner(EditorPlugin *p_plugin, const String &p_reason);
	static EditorDock *rename_editor_dock(EditorInterface *p_editor_interface, const String &p_selector, const String &p_title);
	static void add_control_to_container(EditorPlugin *p_plugin, EditorPlugin::CustomControlContainer p_container, Control *p_control);
	static void remove_control_from_container(EditorPlugin *p_plugin, EditorPlugin::CustomControlContainer p_container, Control *p_control);
};

} // namespace godot

#endif // LSG_EDITOR_HOOKS_H
