extends SceneTree

func _initialize() -> void:
	call_deferred("_check")

func _check() -> void:
	var studio = load("res://scenes/preview.tscn").instantiate()
	root.add_child(studio)
	await process_frame
	var gen = ClassDB.instantiate("NPCGenerator")
	var fields: Dictionary = studio.face_fields
	var original: Dictionary = studio.current_profile.appearance.duplicate()
	for key in ["Cut", "Fringe", "Beard", "expression"]:
		fields[key].select(fields[key].item_count - 1)
		fields[key].item_selected.emit(fields[key].selected)
	fields.hair_color.color = Color("#965534")
	fields.hair_color.color_changed.emit(fields.hair_color.color)
	var saved = gen.deserialize_profile(gen.serialize_profile(studio.current_profile))
	if not saved.success or saved.profile.appearance.hair_style != 95 or saved.profile.appearance.expression != 5 or saved.profile.appearance.hair_color.to_html(false) != "965534":
		push_error("Face controls did not survive serialization")
		quit(1)
		return
	if studio.get_node("Face").get_rect().end.y > studio.size.y:
		push_error("Face panel extends past the viewport")
		quit(1)
		return
	studio.get_node("Face/Content/Reset").pressed.emit()
	if studio.current_profile.appearance != original:
		push_error("Failed to restore seed appearance")
		quit(1)
		return
	print("Face preview controls, serialization and reset passed")
	quit()
