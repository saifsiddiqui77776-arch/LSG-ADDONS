#include "editor_hooks.h"

#include <godot_cpp/classes/editor_interface.hpp>
#include <godot_cpp/classes/editor_plugin.hpp>
#include <godot_cpp/classes/editor_plugin_registration.hpp>
#include <godot_cpp/classes/editor_settings.hpp>
#include <godot_cpp/classes/font.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/theme.hpp>
#include <godot_cpp/classes/texture2d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/color.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

class LSGShellPlugin : public EditorPlugin {
	GDCLASS(LSGShellPlugin, EditorPlugin)

	static constexpr const char *DENSITY_SETTING = "lsg/interface/density";
	Control *base_control = nullptr;
	EditorDock *degraded_panel = nullptr;
	Ref<Theme> original_theme;
	Ref<Theme> active_theme;
	Ref<EditorSettings> editor_settings;

	void _apply_theme() {
		if (base_control == nullptr) {
			base_control = EditorHooks::get_editor_base_control(get_editor_interface());
		}
		if (base_control == nullptr) {
			return;
		}

		Ref<Theme> source_theme = get_editor_interface()->get_editor_theme();
		if (source_theme.is_null()) {
			if (degraded_panel == nullptr) {
				degraded_panel = EditorHooks::show_degraded_banner(this, "editor theme unavailable");
			}
			return;
		}

		Ref<Theme> next_theme;
		next_theme.instantiate();
		next_theme->merge_with(source_theme);
		next_theme->set_color("accent_color", "Editor", Color(0.0, 0.439, 0.878));
		next_theme->set_color("font_color", "Editor", Color(0.753, 0.753, 0.753));
		next_theme->set_default_font_size(_get_touch_density() ? 14 : 12);
		Ref<Resource> font_resource = ResourceLoader::get_singleton()->load("res://addons/lsg/fonts/Roboto-Regular.ttf");
		if (font_resource.is_valid()) {
			Ref<Font> roboto = font_resource;
			next_theme->set_default_font(roboto);
		}
		_load_icon(next_theme, "Save", "res://addons/lsg/icons/save.svg");
		_load_icon(next_theme, "Folder", "res://addons/lsg/icons/folder.svg");
		_load_icon(next_theme, "Play", "res://addons/lsg/icons/play.svg");
		_load_icon(next_theme, "Stop", "res://addons/lsg/icons/stop.svg");
		base_control->set_theme(next_theme);
		active_theme = next_theme;
		UtilityFunctions::print("[LSG] shell theme applied; density=", _get_touch_density() ? "Touch" : "Compact");
	}

	void _load_icon(const Ref<Theme> &p_theme, const StringName &p_name, const String &p_path) {
		Ref<Resource> icon_resource = ResourceLoader::get_singleton()->load(p_path);
		if (icon_resource.is_valid()) {
			Ref<Texture2D> icon = icon_resource;
			p_theme->set_icon(p_name, "EditorIcons", icon);
		}
	}

	bool _get_touch_density() const {
		if (editor_settings.is_null() || !editor_settings->has_setting(DENSITY_SETTING)) {
			return true;
		}
		String density = editor_settings->get_setting(DENSITY_SETTING);
		return density != "Compact";
	}

protected:
	static void _bind_methods() {}

public:
	void _enter_tree() override {
		base_control = EditorHooks::get_editor_base_control(get_editor_interface());
		if (base_control == nullptr) {
			degraded_panel = EditorHooks::show_degraded_banner(this, "editor base control unavailable");
			return;
		}
		original_theme = base_control->get_theme();
		editor_settings = get_editor_interface()->get_editor_settings();
		if (editor_settings.is_valid()) {
			Dictionary density_info;
			density_info["name"] = DENSITY_SETTING;
			density_info["type"] = Variant::STRING;
			density_info["hint"] = PROPERTY_HINT_ENUM;
			density_info["hint_string"] = "Touch,Compact";
			if (!editor_settings->has_setting(DENSITY_SETTING)) {
				editor_settings->set_setting(DENSITY_SETTING, "Touch");
			}
			editor_settings->add_property_info(density_info);
			editor_settings->connect("settings_changed", callable_mp(this, &LSGShellPlugin::_apply_theme));
		}
		_apply_theme();
	}

	void _exit_tree() override {
		if (editor_settings.is_valid() && editor_settings->is_connected("settings_changed", callable_mp(this, &LSGShellPlugin::_apply_theme))) {
			editor_settings->disconnect("settings_changed", callable_mp(this, &LSGShellPlugin::_apply_theme));
		}
		if (base_control != nullptr) {
			base_control->set_theme(original_theme);
		}
		if (degraded_panel != nullptr) {
			remove_dock(degraded_panel);
			memdelete(degraded_panel);
			degraded_panel = nullptr;
		}
		active_theme.unref();
		original_theme.unref();
		base_control = nullptr;
		editor_settings.unref();
	}
};

void lsg_shell_register_plugin() {
	GDREGISTER_INTERNAL_CLASS(LSGShellPlugin);
	EditorPlugins::add_by_type<LSGShellPlugin>();
}

void lsg_shell_unregister_plugin() {
	EditorPlugins::remove_by_type<LSGShellPlugin>();
}
