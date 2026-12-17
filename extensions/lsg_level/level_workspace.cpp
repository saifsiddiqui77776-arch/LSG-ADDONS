#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/editor_dock.hpp>
#include <godot_cpp/classes/editor_interface.hpp>
#include <godot_cpp/classes/editor_plugin.hpp>
#include <godot_cpp/classes/editor_plugin_registration.hpp>
#include <godot_cpp/classes/editor_selection.hpp>
#include <godot_cpp/classes/editor_settings.hpp>
#include <godot_cpp/classes/file_access.hpp>
#include <godot_cpp/classes/file_system_dock.hpp>
#include <godot_cpp/classes/h_box_container.hpp>
#include <godot_cpp/classes/h_flow_container.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/json.hpp>
#include <godot_cpp/classes/line_edit.hpp>
#include <godot_cpp/classes/menu_button.hpp>
#include <godot_cpp/classes/os.hpp>
#include <godot_cpp/classes/popup_menu.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/tab_bar.hpp>
#include <godot_cpp/classes/v_box_container.hpp>
#include <godot_cpp/classes/window.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include "../lsg_shell/editor_hooks.h"

using namespace godot;

class LSGLevelPlugin : public EditorPlugin {
	GDCLASS(LSGLevelPlugin, EditorPlugin)

	enum MenuAction {
		MENU_SAVE_LEVEL = 1,
		MENU_SHOW_OUTLINER = 2,
		MENU_SHOW_DETAILS = 3,
		MENU_SHOW_CONTENT = 4,
		MENU_SHOW_OUTPUT = 5,
		MENU_SHOW_CMD = 6,
		MENU_SHOW_HOME = 7,
		MENU_SHOW_ABOUT = 8,
	};

	EditorDock *cmd_dock = nullptr;
	EditorDock *level_dock = nullptr;
	EditorDock *home_dock = nullptr;
	VBoxContainer *home_content = nullptr;
	VBoxContainer *cmd_content = nullptr;
	LineEdit *command_input = nullptr;
	Label *command_result = nullptr;
	Label *level_name_label = nullptr;
	TabBar *level_tabs = nullptr;
	PackedStringArray open_asset_paths;
	Dictionary terminology;
	bool refreshing_level_tabs = false;
	Label *status_label = nullptr;
	EditorDock *outliner_dock = nullptr;
	EditorDock *details_dock = nullptr;
	EditorDock *content_dock = nullptr;
	EditorDock *output_dock = nullptr;
	EditorDock *degraded_panel = nullptr;
	VBoxContainer *top_toolbar = nullptr;
	HFlowContainer *viewport_toolbar = nullptr;
	Vector<EditorDock *> renamed_docks;
	Vector<String> original_titles;
	String locale_code = "en";

	String _term(const String &p_key, const String &p_fallback) const {
		if (!terminology.has(p_key)) {
			return p_fallback;
		}
		Dictionary localized = terminology[p_key];
		Variant translated = localized.get(locale_code, localized.get("en", p_fallback));
		return translated;
	}

	void _load_terminology() {
		const String json_text = FileAccess::get_file_as_string("res://addons/lsg/branding/terms.json");
		Variant parsed = JSON::parse_string(json_text);
		if (parsed.get_type() == Variant::DICTIONARY) {
			Dictionary document = parsed;
			terminology = document.get("terms", Dictionary());
		}
		String system_locale = OS::get_singleton()->get_locale_language().to_lower();
		if (system_locale.begins_with("hi")) {
			locale_code = "hi";
		} else if (system_locale.begins_with("zh")) {
			locale_code = "zh";
		}
	}

	Button *_make_button(const String &p_text, const String &p_tooltip = String(), bool p_disabled = false) {
		Button *button = memnew(Button);
		button->set_text(p_text);
		button->set_custom_minimum_size(Vector2(68, 44));
		button->set_focus_mode(Control::FOCUS_NONE);
		if (!p_tooltip.is_empty()) {
			button->set_tooltip_text(p_tooltip);
		}
		button->set_disabled(p_disabled);
		return button;
	}

	MenuButton *_make_menu(const String &p_text, bool p_enabled = true, const String &p_tooltip = String()) {
		MenuButton *menu = memnew(MenuButton);
		menu->set_text(p_text);
		menu->set_custom_minimum_size(Vector2(68, 44));
		menu->set_focus_mode(Control::FOCUS_NONE);
		menu->set_disabled(!p_enabled);
		if (!p_tooltip.is_empty()) {
			menu->set_tooltip_text(p_tooltip);
		}
		return menu;
	}

	void _remember_and_rename(const String &p_selector, const String &p_title, EditorDock **r_dock) {
		*r_dock = EditorHooks::rename_editor_dock(get_editor_interface(), p_selector, p_title);
		if (*r_dock != nullptr) {
			renamed_docks.push_back(*r_dock);
			original_titles.push_back(p_selector);
		}
	}

	void _build_menus(HFlowContainer *p_row) {
		MenuButton *file_menu = _make_menu(_term("file", "File"));
		PopupMenu *file_popup = file_menu->get_popup();
		file_popup->add_item("Save Level", MENU_SAVE_LEVEL);
		file_popup->add_item("Home", MENU_SHOW_HOME);
		file_popup->connect("id_pressed", callable_mp(this, &LSGLevelPlugin::_on_file_action));
		p_row->add_child(file_menu);

		MenuButton *window_menu = _make_menu(_term("window", "Window"));
		PopupMenu *window_popup = window_menu->get_popup();
		if (outliner_dock != nullptr) window_popup->add_item("Outliner", MENU_SHOW_OUTLINER);
		if (details_dock != nullptr) window_popup->add_item("Details", MENU_SHOW_DETAILS);
		if (content_dock != nullptr) window_popup->add_item("Content Browser", MENU_SHOW_CONTENT);
		if (output_dock != nullptr) window_popup->add_item("Output Log", MENU_SHOW_OUTPUT);
		window_popup->add_item("Cmd", MENU_SHOW_CMD);
		window_popup->connect("id_pressed", callable_mp(this, &LSGLevelPlugin::_on_window_action));
		p_row->add_child(window_menu);

		const char *disabled_menus[] = {"Edit", "Tools", "Build", "Select", "Actor"};
		const char *tooltips[] = {"Coming in Phase 3", "Coming in Phase 3", "Coming in Phase 13", "Coming in Phase 3", "Coming in Phase 3"};
		for (int i = 0; i < 5; i++) {
			p_row->add_child(_make_menu(disabled_menus[i], false, tooltips[i]));
		}
		MenuButton *help_menu = _make_menu(_term("help", "Help"));
		help_menu->get_popup()->add_item(_term("about_licenses", "About / Licenses"), MENU_SHOW_ABOUT);
		help_menu->get_popup()->connect("id_pressed", callable_mp(this, &LSGLevelPlugin::_on_file_action));
		p_row->add_child(help_menu);
	}

	void _show_about() {
		Window *dialog = memnew(Window);
		dialog->set_title("About LSG ENGINE");
		dialog->set_size(Vector2i(420, 300));
		VBoxContainer *content = memnew(VBoxContainer);
		content->set_anchors_and_offsets_preset(Control::PRESET_FULL_RECT);
		content->set_custom_minimum_size(Vector2(360, 240));
		Label *title = memnew(Label);
		title->set_text(_term("project_name", "LSG ENGINE"));
		title->add_theme_font_size_override("font_size", 22);
		content->add_child(title);
		Label *details = memnew(Label);
		details->set_text("Phone-first editor addon suite for Godot 4.8.\nIndependent project; not affiliated with Godot.\nNot affiliated with Epic Games.\n\nGodot and godot-cpp: MIT License.\nRoboto fonts: Apache License 2.0.\nLSG icons: original project assets.\nSee licenses/ for full notices.");
		content->add_child(details);
		dialog->add_child(content);
		dialog->connect("close_requested", callable_mp(static_cast<Node *>(dialog), &Node::queue_free));
		get_editor_interface()->popup_dialog_centered(dialog, Vector2i(420, 300));
	}

	void _build_top_toolbar() {
		top_toolbar = memnew(VBoxContainer);
		top_toolbar->set_name("LSGMainToolbar");

		HFlowContainer *menu_row = memnew(HFlowContainer);
		_build_menus(menu_row);
		level_name_label = memnew(Label);
		level_name_label->set_text(_term("level_name", "No Level Open"));
		level_name_label->set_custom_minimum_size(Vector2(120, 36));
		menu_row->add_child(level_name_label);
		Label *project_title = memnew(Label);
		project_title->set_text(_term("project_name", "LSG ENGINE"));
		project_title->set_h_size_flags(Control::SIZE_EXPAND_FILL);
		project_title->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_RIGHT);
		menu_row->add_child(project_title);
		top_toolbar->add_child(menu_row);

		level_tabs = memnew(TabBar);
		level_tabs->set_name("LSGLevelTabs");
		level_tabs->set_custom_minimum_size(Vector2(0, 44));
		level_tabs->connect("tab_changed", callable_mp(this, &LSGLevelPlugin::_on_level_tab_changed));
		top_toolbar->add_child(level_tabs);

		Button *open_asset_button = _make_button("+ Asset", "Open the selected Content Browser resource in its native editor.");
		open_asset_button->connect("pressed", callable_mp(this, &LSGLevelPlugin::_open_selected_asset));
		top_toolbar->add_child(open_asset_button);

		HFlowContainer *action_row = memnew(HFlowContainer);
		Button *save_button = _make_button(_term("save", "Save"));
		save_button->connect("pressed", callable_mp(this, &LSGLevelPlugin::_save_scene));
		action_row->add_child(save_button);
		Button *home_button = _make_button(_term("home", "Home"));
		home_button->connect("pressed", callable_mp(this, &LSGLevelPlugin::_show_home));
		action_row->add_child(home_button);

		Button *content_button = _make_button(_term("browse_content", "Browse Content"));
		content_button->connect("pressed", callable_mp(this, &LSGLevelPlugin::_show_content_browser));
		action_row->add_child(content_button);

		action_row->add_child(_make_button("Selection Mode", "Coming in Phase 7", true));
		action_row->add_child(_make_button("Quick Add +", "Coming in Phase 3", true));
		action_row->add_child(_make_button("Blueprints", "Coming in Phase 4", true));
		action_row->add_child(_make_button("Cinematics", "Coming in Phase 12", true));

		Button *play_button = _make_button(_term("play", "Play"));
		play_button->connect("pressed", callable_mp(this, &LSGLevelPlugin::_play_scene));
		action_row->add_child(play_button);
		action_row->add_child(_make_button("Platforms", "Coming in Phase 13", true));
		top_toolbar->add_child(action_row);

		status_label = memnew(Label);
		status_label->set_name("LSGStatus");
		status_label->set_text("Editor ready.");
		top_toolbar->add_child(status_label);

		level_dock = memnew(EditorDock);
		level_dock->set_name("LSGLevelDock");
		level_dock->set_title("Level");
		level_dock->set_default_slot(EditorDock::DOCK_SLOT_LEFT_UL);
		level_dock->add_child(top_toolbar);
		add_dock(level_dock);
		level_dock->make_visible();
	}

	void _build_home_dock() {
		home_dock = memnew(EditorDock);
		home_dock->set_name("LSGHomeDock");
		home_dock->set_title("LSG Home");
		home_dock->set_default_slot(EditorDock::DOCK_SLOT_LEFT_UL);

		home_content = memnew(VBoxContainer);
		home_content->set_custom_minimum_size(Vector2(280, 180));
		Label *title = memnew(Label);
		title->set_text("LSG ENGINE");
		title->add_theme_font_size_override("font_size", 20);
		home_content->add_child(title);
		Label *subtitle = memnew(Label);
		subtitle->set_text("Open a level to continue editing.");
		home_content->add_child(subtitle);
		Label *recent_title = memnew(Label);
		recent_title->set_text(_term("open_levels", "Open Levels"));
		home_content->add_child(recent_title);
		home_dock->add_child(home_content);
		add_dock(home_dock);
		home_dock->set_visible(false);
		_refresh_home_levels();
	}

	void _refresh_home_levels() {
		if (home_content == nullptr) {
			return;
		}
		while (home_content->get_child_count() > 3) {
			Node *child = home_content->get_child(3);
			home_content->remove_child(child);
			memdelete(child);
		}
		PackedStringArray scenes = get_editor_interface()->get_open_scenes();
		if (scenes.is_empty()) {
			Label *empty = memnew(Label);
			empty->set_text("No levels open. Use Scene > Open.");
			home_content->add_child(empty);
			return;
		}
		for (int32_t i = 0; i < scenes.size(); i++) {
			const String path = scenes[i];
			Button *scene_button = _make_button(path.get_file().get_basename());
			scene_button->set_tooltip_text(path);
			scene_button->connect("pressed", callable_mp(this, &LSGLevelPlugin::_open_home_scene).bind(path));
			home_content->add_child(scene_button);
		}
	}

	void _open_home_scene(const String &p_path) {
		if (!p_path.is_empty()) {
			get_editor_interface()->open_scene_from_path(p_path);
			if (home_dock != nullptr) {
				home_dock->set_visible(false);
			}
		}
	}

	void _show_home() {
		_refresh_home_levels();
		if (home_dock != nullptr) {
			home_dock->make_visible();
		}
	}

	void _build_viewport_toolbar() {
		viewport_toolbar = memnew(HFlowContainer);
		viewport_toolbar->set_name("LSGViewportToolbar");
		Button *outliner_button = _make_button(_term("outliner_button", "Outliner"));
		outliner_button->connect("pressed", callable_mp(this, &LSGLevelPlugin::_toggle_outliner));
		viewport_toolbar->add_child(outliner_button);
		Button *details_button = _make_button(_term("details_button", "Details"));
		details_button->connect("pressed", callable_mp(this, &LSGLevelPlugin::_toggle_details));
		viewport_toolbar->add_child(details_button);
		Button *content_button = _make_button(_term("content_button", "Content"));
		content_button->connect("pressed", callable_mp(this, &LSGLevelPlugin::_toggle_content));
		viewport_toolbar->add_child(content_button);
		Button *immersive_button = _make_button(_term("immersive", "Immersive"));
		immersive_button->connect("pressed", callable_mp(this, &LSGLevelPlugin::_toggle_immersive));
		viewport_toolbar->add_child(immersive_button);
		viewport_toolbar->add_child(_make_button("Select", "Coming in Phase 3", true));
		viewport_toolbar->add_child(_make_button("Move", "Coming in Phase 3", true));
		viewport_toolbar->add_child(_make_button("Rotate", "Coming in Phase 3", true));
		viewport_toolbar->add_child(_make_button("Scale", "Coming in Phase 3", true));
		viewport_toolbar->add_child(_make_button("World / Local", "Coming in Phase 3", true));
		viewport_toolbar->add_child(_make_button("Snap 10", "Coming in Phase 3", true));
		EditorHooks::add_control_to_container(this, CONTAINER_SPATIAL_EDITOR_MENU, viewport_toolbar);
	}

	void _toggle_outliner() {
		if (outliner_dock != nullptr) {
			outliner_dock->set_visible(!outliner_dock->is_visible());
		}
	}

	void _toggle_details() {
		if (details_dock != nullptr) {
			details_dock->set_visible(!details_dock->is_visible());
		}
	}

	void _toggle_content() {
		if (content_dock != nullptr) {
			content_dock->set_visible(!content_dock->is_visible());
		}
	}

	void _toggle_immersive() {
		EditorInterface *editor_interface = get_editor_interface();
		if (editor_interface != nullptr) {
			editor_interface->set_distraction_free_mode(!editor_interface->is_distraction_free_mode_enabled());
		}
	}

	void _build_command_dock() {
		cmd_dock = memnew(EditorDock);
		cmd_dock->set_name("LSGCmdDock");
		cmd_dock->set_title(_term("cmd", "Cmd"));
		cmd_dock->set_default_slot(EditorDock::DOCK_SLOT_BOTTOM);

		cmd_content = memnew(VBoxContainer);
		cmd_content->set_custom_minimum_size(Vector2(0, 72));
		HBoxContainer *command_row = memnew(HBoxContainer);
		command_input = memnew(LineEdit);
		command_input->set_placeholder("Commands: help, save, play, stop");
		command_input->set_h_size_flags(Control::SIZE_EXPAND_FILL);
		command_input->connect("text_submitted", callable_mp(this, &LSGLevelPlugin::_run_command));
		command_row->add_child(command_input);
		Button *run_button = _make_button("Run");
		run_button->connect("pressed", callable_mp(this, &LSGLevelPlugin::_run_command_from_button));
		command_row->add_child(run_button);
		cmd_content->add_child(command_row);

		command_result = memnew(Label);
		command_result->set_text("Type help to see working commands.");
		cmd_content->add_child(command_result);
		cmd_dock->add_child(cmd_content);
		add_dock(cmd_dock);
	}

	void _save_scene() {
		Error result = get_editor_interface()->save_scene();
		if (status_label != nullptr) {
			status_label->set_text(result == OK ? "Level saved." : "Save failed; check Output Log.");
		}
		if (command_result != nullptr && result != OK) {
			command_result->set_text("Save failed; check Output Log.");
		}
	}

	void _play_scene() {
		get_editor_interface()->play_main_scene();
		if (status_label != nullptr) {
			status_label->set_text("Play requested.");
		}
	}

	void _stop_scene() {
		get_editor_interface()->stop_playing_scene();
		if (status_label != nullptr) {
			status_label->set_text("Play stopped.");
		}
	}

	void _show_content_browser() {
		if (content_dock != nullptr) {
			content_dock->make_visible();
		}
	}

	void _open_selected_asset() {
		PackedStringArray selected_paths = get_editor_interface()->get_selected_paths();
		if (selected_paths.is_empty()) {
			if (status_label != nullptr) {
				status_label->set_text("Select a resource in Content Browser first.");
			}
			_show_content_browser();
			return;
		}
		String path = selected_paths[0];
		Ref<Resource> resource = ResourceLoader::get_singleton()->load(path);
		if (resource.is_null()) {
			if (status_label != nullptr) {
				status_label->set_text("Selected item is not an openable resource.");
			}
			return;
		}
		if (open_asset_paths.find(path) < 0) {
			open_asset_paths.push_back(path);
		}
		get_editor_interface()->edit_resource(resource);
		_refresh_level_tabs(String("asset:") + path);
		if (status_label != nullptr) {
			status_label->set_text("Asset opened: " + path.get_file());
		}
	}

	void _run_command_from_button() {
		if (command_input != nullptr) {
			_run_command(command_input->get_text());
		}
	}

	void _run_command(const String &p_command) {
		String command = p_command.strip_edges().to_lower();
		if (command == "help") {
			command_result->set_text("Commands: help, save, play, stop");
		} else if (command == "save") {
			_save_scene();
		} else if (command == "play") {
			_play_scene();
			command_result->set_text("Play requested.");
		} else if (command == "stop") {
			_stop_scene();
			command_result->set_text("Play stopped.");
		} else if (!command.is_empty()) {
			command_result->set_text("Unknown command. Type help.");
		}
		command_input->clear();
	}

	void _show_cmd() {
		if (cmd_dock != nullptr) {
			cmd_dock->make_visible();
		}
	}

	void _on_file_action(int32_t p_id) {
		if (p_id == MENU_SAVE_LEVEL) {
			_save_scene();
		} else if (p_id == MENU_SHOW_HOME) {
			_show_home();
		} else if (p_id == MENU_SHOW_ABOUT) {
			_show_about();
		}
	}

	void _on_window_action(int32_t p_id) {
		EditorDock *dock = nullptr;
		switch (p_id) {
			case MENU_SHOW_OUTLINER: dock = outliner_dock; break;
			case MENU_SHOW_DETAILS: dock = details_dock; break;
			case MENU_SHOW_CONTENT: dock = content_dock; break;
			case MENU_SHOW_OUTPUT: dock = output_dock; break;
			case MENU_SHOW_CMD: dock = cmd_dock; break;
		}
		if (dock != nullptr) {
			dock->make_visible();
		}
	}

	void _on_scene_changed(Node *p_scene_root) {
		if (level_name_label != nullptr) {
			level_name_label->set_text(p_scene_root != nullptr ? p_scene_root->get_name() : "No Level Open");
		}
		_refresh_level_tabs();
		_refresh_home_levels();
		_update_scene_summary();
	}

	void _refresh_level_tabs(const String &p_active_asset = String()) {
		if (level_tabs == nullptr) {
			return;
		}
		refreshing_level_tabs = true;
		level_tabs->clear_tabs();
		EditorInterface *editor_interface = get_editor_interface();
		PackedStringArray scenes = editor_interface->get_open_scenes();
		String active_path;
		Node *root = editor_interface->get_edited_scene_root();
		if (root != nullptr) {
			active_path = root->get_scene_file_path();
		}
		int32_t active_tab = -1;
		for (int32_t i = 0; i < scenes.size(); i++) {
			String path = scenes[i];
			int32_t tab = level_tabs->get_tab_count();
			level_tabs->add_tab(path.get_file().get_basename());
			level_tabs->set_tab_tooltip(tab, path);
			level_tabs->set_tab_metadata(tab, String("scene:") + path);
			if (path == active_path) {
				active_tab = tab;
			}
		}
		for (int32_t i = 0; i < open_asset_paths.size(); i++) {
			String path = open_asset_paths[i];
			int32_t tab = level_tabs->get_tab_count();
			level_tabs->add_tab(path.get_file().get_basename());
			level_tabs->set_tab_tooltip(tab, path);
			level_tabs->set_tab_metadata(tab, String("asset:") + path);
			if (p_active_asset == String("asset:") + path) {
				active_tab = tab;
			}
		}
		if (active_tab >= 0) {
			level_tabs->set_current_tab(active_tab);
		}
		level_tabs->set_visible(scenes.size() > 0);
		refreshing_level_tabs = false;
	}

	void _on_level_tab_changed(int32_t p_tab) {
		if (refreshing_level_tabs || level_tabs == nullptr || p_tab < 0 || p_tab >= level_tabs->get_tab_count()) {
			return;
		}
		String tab_id = level_tabs->get_tab_metadata(p_tab);
		if (tab_id.begins_with("scene:")) {
			get_editor_interface()->open_scene_from_path(tab_id.trim_prefix("scene:"));
		} else if (tab_id.begins_with("asset:")) {
			Ref<Resource> resource = ResourceLoader::get_singleton()->load(tab_id.trim_prefix("asset:"));
			if (resource.is_valid()) {
				get_editor_interface()->edit_resource(resource);
			}
		}
	}

	int32_t _count_actors(Node *p_node) const {
		if (p_node == nullptr) {
			return 0;
		}
		int32_t total = p_node->get_child_count();
		for (int32_t i = 0; i < p_node->get_child_count(); i++) {
			total += _count_actors(p_node->get_child(i));
		}
		return total;
	}

	void _update_scene_summary() {
		if (status_label == nullptr) {
			return;
		}
		Node *root = get_editor_interface()->get_edited_scene_root();
		int32_t actor_count = root != nullptr ? _count_actors(root) : 0;
		int32_t selected_count = 0;
		EditorSelection *selection = get_editor_interface()->get_selection();
		if (selection != nullptr) {
			selected_count = selection->get_selected_nodes().size();
		}
		status_label->set_text(String::num_int64(actor_count) + " actors (" + String::num_int64(selected_count) + " selected)");
	}

	void _on_selection_changed() {
		_update_scene_summary();
	}

protected:
	static void _bind_methods() {}

public:
	void _enter_tree() override {
		_load_terminology();
		EditorInterface *editor_interface = get_editor_interface();
		if (editor_interface == nullptr) {
			degraded_panel = EditorHooks::show_degraded_banner(this, "editor interface unavailable");
			return;
		}
		if (EditorHooks::get_editor_base_control(editor_interface) == nullptr) {
			degraded_panel = EditorHooks::show_degraded_banner(this, "editor base control unavailable");
			return;
		}

		_remember_and_rename("Scene", _term("outliner_button", "Outliner"), &outliner_dock);
		_remember_and_rename("Inspector", _term("details_button", "Details"), &details_dock);
		_remember_and_rename("FileSystem", _term("browse_content", "Content Browser"), &content_dock);
		_remember_and_rename("Output", _term("output_log", "Output Log"), &output_dock);

		_build_top_toolbar();
		_build_home_dock();
		_build_viewport_toolbar();
		_build_command_dock();
		level_name_label->set_text(editor_interface->get_edited_scene_root() != nullptr ? editor_interface->get_edited_scene_root()->get_name() : "No Level Open");
		_refresh_level_tabs();

		connect("scene_changed", callable_mp(this, &LSGLevelPlugin::_on_scene_changed));
		EditorSelection *selection = editor_interface->get_selection();
		if (selection != nullptr) {
			selection->connect("selection_changed", callable_mp(this, &LSGLevelPlugin::_on_selection_changed));
		}
		_update_scene_summary();
		if (outliner_dock == nullptr || details_dock == nullptr || content_dock == nullptr || output_dock == nullptr) {
			degraded_panel = EditorHooks::show_degraded_banner(this, "one or more native editor docks were not found; native panels remain available");
		}
	}

	void _exit_tree() override {
		EditorSelection *selection = get_editor_interface()->get_selection();
		if (selection != nullptr && selection->is_connected("selection_changed", callable_mp(this, &LSGLevelPlugin::_on_selection_changed))) {
			selection->disconnect("selection_changed", callable_mp(this, &LSGLevelPlugin::_on_selection_changed));
		}
		if (is_connected("scene_changed", callable_mp(this, &LSGLevelPlugin::_on_scene_changed))) {
			disconnect("scene_changed", callable_mp(this, &LSGLevelPlugin::_on_scene_changed));
		}
		if (top_toolbar != nullptr) {
			if (level_dock != nullptr) {
				remove_dock(level_dock);
				memdelete(level_dock);
				level_dock = nullptr;
			}
			top_toolbar = nullptr;
		}
		if (home_dock != nullptr) {
			remove_dock(home_dock);
			memdelete(home_dock);
			home_dock = nullptr;
			home_content = nullptr;
		}
		if (viewport_toolbar != nullptr) {
			EditorHooks::remove_control_from_container(this, CONTAINER_SPATIAL_EDITOR_MENU, viewport_toolbar);
			memdelete(viewport_toolbar);
			viewport_toolbar = nullptr;
		}
		if (status_label != nullptr) {
			status_label = nullptr;
		}
		level_tabs = nullptr;
		if (cmd_dock != nullptr) {
			remove_dock(cmd_dock);
			memdelete(cmd_dock);
			cmd_dock = nullptr;
		}
		if (degraded_panel != nullptr) {
			remove_dock(degraded_panel);
			memdelete(degraded_panel);
			degraded_panel = nullptr;
		}
		for (int32_t i = 0; i < renamed_docks.size(); i++) {
			EditorDock *dock = renamed_docks[i];
			if (dock != nullptr) {
				dock->set_title(original_titles[i]);
			}
		}
		renamed_docks.clear();
		original_titles.clear();
	}
};

void lsg_level_register_plugin() {
	GDREGISTER_INTERNAL_CLASS(LSGLevelPlugin);
	EditorPlugins::add_by_type<LSGLevelPlugin>();
}

void lsg_level_unregister_plugin() {
	EditorPlugins::remove_by_type<LSGLevelPlugin>();
}
