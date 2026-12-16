#ifndef LSG_EDITOR_HOOKS_H
#define LSG_EDITOR_HOOKS_H

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/editor_dock.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

class EditorInterface;
class EditorPlugin;

class EditorHooks {
public:
	static Control *get_editor_base_control(EditorInterface *p_editor_interface);
	static EditorDock *show_degraded_banner(EditorPlugin *p_plugin, const String &p_reason);
};

} // namespace godot

#endif // LSG_EDITOR_HOOKS_H
