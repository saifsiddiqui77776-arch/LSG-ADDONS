#include "lsg_touch_controls.h"

#include <godot_cpp/classes/circle_shape2d.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/texture2d.hpp>
#include <godot_cpp/classes/viewport.hpp>
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void LSGTouchControls::_ready() {
	const StringName actions[] = {
		StringName("lsg_move_forward"),
		StringName("lsg_move_back"),
		StringName("lsg_move_left"),
		StringName("lsg_move_right"),
		StringName("lsg_jump"),
	};
	const String textures[] = {
		"res://addons/lsg/icons/touch_up.svg",
		"res://addons/lsg/icons/touch_down.svg",
		"res://addons/lsg/icons/touch_left.svg",
		"res://addons/lsg/icons/touch_right.svg",
		"res://addons/lsg/icons/touch_jump.svg",
	};
	Ref<CircleShape2D> circle;
	circle.instantiate();
	circle->set_radius(48.0f);
	for (int32_t i = 0; i < 5; i++) {
		TouchScreenButton *button = memnew(TouchScreenButton);
		button->set_action(actions[i]);
		button->set_shape(circle);
		button->set_passby_press(true);
		button->set_visibility_mode(TouchScreenButton::VISIBILITY_TOUCHSCREEN_ONLY);
		Ref<Resource> texture_resource = ResourceLoader::get_singleton()->load(textures[i]);
		if (texture_resource.is_valid()) {
			Ref<Texture2D> texture = texture_resource;
			button->set_texture_normal(texture);
		}
		add_child(button);
		buttons.push_back(button);
	}
	Viewport *viewport = get_viewport();
	if (viewport != nullptr) {
		viewport->connect("size_changed", callable_mp(this, &LSGTouchControls::_layout_buttons));
	}
	_layout_buttons();
}

void LSGTouchControls::_layout_buttons() {
	Viewport *viewport = get_viewport();
	if (viewport == nullptr || buttons.size() != 5) {
		return;
	}
	Vector2 size = viewport->get_visible_rect().size;
	buttons[0]->set_position(Vector2(132.0f, size.y - 174.0f));
	buttons[1]->set_position(Vector2(132.0f, size.y - 66.0f));
	buttons[2]->set_position(Vector2(78.0f, size.y - 120.0f));
	buttons[3]->set_position(Vector2(186.0f, size.y - 120.0f));
	buttons[4]->set_position(Vector2(size.x - 126.0f, size.y - 126.0f));
}

void godot::lsg_touch_controls_register_types() {
	GDREGISTER_CLASS(LSGTouchControls);
}
