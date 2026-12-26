#pragma once

// =====================================================
// Shared dimensions and coordinates for the restaurant.
// Local coordinate system:
//   +Z = front / main entrance
//   -Z = rear / kitchen exterior door
//   +X = right side when entering
//   -X = left side when entering
// =====================================================
namespace KrustyKrabLayout
{
    // -------------------------------------------------
    // Restaurant world placement
    // -------------------------------------------------
    const float WORLD_CENTER_X = 0.0f;
    const float WORLD_CENTER_Z = 2.70625f;

    // -------------------------------------------------
    // Dining hall extension
    // The rear rooms and their partition stay fixed.
    // The hall already had a 50% extension in the previous
    // version. This revision adds another 50% of the CURRENT
    // hall depth, only toward the front (+Z).
    // Original depth:       6.870 units.
    // Previous depth:      10.305 units.
    // New depth:           15.458 units.
    // -------------------------------------------------
    const float DINING_PARTITION_FRONT_Z = -0.97f;
    const float ORIGINAL_FRONT_GLASS_Z = 5.90f;
    const float DINING_HALL_ORIGINAL_DEPTH =
        ORIGINAL_FRONT_GLASS_Z - DINING_PARTITION_FRONT_Z;

    const float DINING_HALL_FIRST_EXTENSION =
        DINING_HALL_ORIGINAL_DEPTH * 0.50f;
    const float DINING_HALL_PREVIOUS_DEPTH =
        DINING_HALL_ORIGINAL_DEPTH + DINING_HALL_FIRST_EXTENSION;
    const float DINING_HALL_SECOND_EXTENSION =
        DINING_HALL_PREVIOUS_DEPTH * 0.50f;
    const float DINING_HALL_EXTRA_DEPTH =
        DINING_HALL_FIRST_EXTENSION + DINING_HALL_SECOND_EXTENSION;
    const float DINING_HALL_CURRENT_DEPTH =
        DINING_HALL_ORIGINAL_DEPTH + DINING_HALL_EXTRA_DEPTH;

    // The roof's rear edge remains fixed; only its front edge moves.
    const float ROOF_BACK_Z = -5.75f;
    const float ROOF_FRONT_Z = 5.75f + DINING_HALL_EXTRA_DEPTH;
    const float ROOF_CENTER_Z = (ROOF_BACK_Z + ROOF_FRONT_Z) * 0.5f;
    const float ROOF_DEPTH_RADIUS = (ROOF_FRONT_Z - ROOF_BACK_Z) * 0.5f;

    // -------------------------------------------------
    // Foundation footprint
    // -------------------------------------------------
    const float OUTER_HALF_WIDTH = 8.40f;
    const float INNER_HALF_WIDTH = 7.65f;
    const float OUTER_BACK_Z = -6.40f;
    const float INNER_BACK_Z = -5.65f;
    const float INNER_FRONT_Z = ROOF_FRONT_Z - 0.10f;
    const float OUTER_FRONT_Z = ROOF_FRONT_Z + 0.65f;
    const float FOUNDATION_HEIGHT = 0.65f;

    // -------------------------------------------------
    // Front glass facade and main entrance
    // -------------------------------------------------
    const float FRONT_GLASS_Z = ROOF_FRONT_Z + 0.15f;
    const float FRONT_GLASS_LEFT = -7.80f;
    const float FRONT_GLASS_RIGHT = 7.80f;
    const float FRONT_BASE_Y = 0.65f;
    const float FRONT_TOP_Y = 3.20f;
    const float FRONT_DOOR_HALF_WIDTH = 1.35f;
    const float FRONT_DOOR_GLASS_HALF_WIDTH = 1.20f;
    const float FRONT_DOOR_HEIGHT = 2.90f;

    // -------------------------------------------------
    // Rear wooden wall and external kitchen door
    // Door is reduced in height and shifted slightly to +X,
    // while remaining fully inside the central kitchen room.
    // -------------------------------------------------
    const float BACK_WALL_OUTER_Z = -6.30f;
    const float BACK_WALL_INNER_Z = -5.75f;
    const float BACK_WALL_LEFT = -7.80f;
    const float BACK_WALL_RIGHT = 7.80f;
    const float BACK_WALL_BASE_Y = 0.65f;
    const float BACK_WALL_TOP_Y = 3.20f;

    const float BACK_DOOR_CENTER_X = 0.75f;
    const float BACK_DOOR_HALF_WIDTH = 1.125f;
    const float BACK_DOOR_BOTTOM_Y = 0.08f;
    const float BACK_DOOR_SPRING_Y = 1.25f;
    const float BACK_DOOR_STRAIGHT_HEIGHT =
        BACK_DOOR_SPRING_Y - BACK_DOOR_BOTTOM_Y;
    const float BACK_DOOR_ARCH_HEIGHT = 1.15f;
    const float BACK_DOOR_TOP_Y =
        BACK_DOOR_SPRING_Y + BACK_DOOR_ARCH_HEIGHT;
    const float BACK_DOOR_DEPTH = 0.50f;

    // -------------------------------------------------
    // Barrel roof: stretched only along the front dining
    // side while the rear edge stays at its old position.
    // -------------------------------------------------
    const float ROOF_LEFT_X = -7.80f;
    const float ROOF_RIGHT_X = 7.80f;
    const float ROOF_SPRING_Y = 3.20f;
    const float ROOF_ARCH_HEIGHT = 2.45f;

    // -------------------------------------------------
    // External wooden side arches
    // Their Z profile follows the enlarged roof profile.
    // -------------------------------------------------
    const float SIDE_ARCH_LEFT_X1 = -8.25f;
    const float SIDE_ARCH_LEFT_X2 = -7.80f;
    const float SIDE_ARCH_RIGHT_X1 = 7.80f;
    const float SIDE_ARCH_RIGHT_X2 = 8.25f;
    const float SIDE_ARCH_CENTER_Z = ROOF_CENTER_Z;
    const float SIDE_ARCH_HALF_DEPTH = ROOF_DEPTH_RADIUS + 0.55f;
    const float SIDE_ARCH_SPRING_Y = 3.20f;
    const float SIDE_ARCH_HEIGHT = 3.00f;
    const float SIDE_ARCH_THICKNESS = 0.55f;

    // -------------------------------------------------
    // Interior green floor
    // It reaches both entrance thresholds and the front hall extension.
    // -------------------------------------------------
    const float FLOOR_LEFT_X = -7.65f;
    const float FLOOR_RIGHT_X = 7.65f;
    const float FLOOR_BACK_Z = -5.90f;
    const float FLOOR_FRONT_Z = FRONT_GLASS_Z;
    const float FLOOR_Y = 0.08f;

    // -------------------------------------------------
    // Interior support columns
    // Keep the pair symmetrical across X. Move both columns
    // to the midpoint of the newly enlarged dining hall along Z.
    // This keeps them away from the fixed rear-room partition
    // and avoids placing them too close to the new front entrance.
    // -------------------------------------------------
    const float INTERIOR_POST_HALF_WIDTH = 0.25f;
    const float INTERIOR_POST_HALF_DEPTH = 0.25f;
    const float INTERIOR_POST_CENTER_X = 5.55f;
    const float INTERIOR_POST_CENTER_Z =
        (DINING_PARTITION_FRONT_Z + ROOF_FRONT_Z) * 0.50f;
    const float INTERIOR_POST_BOTTOM_Y = FLOOR_Y;
    const float INTERIOR_POST_TOP_Y = 5.52f;

    // =====================================================
    // Rear rooms and metal partition toward the dining hall
    // Room footprint/depth deliberately stays unchanged.
    // =====================================================
    const float ROOM_LEFT_X = -7.65f;
    const float ROOM_RIGHT_X = 7.65f;
    const float ROOM_BACK_INNER_Z = -5.75f;
    const float ROOM_PARTITION_BACK_Z = -1.15f;
    const float ROOM_PARTITION_FRONT_Z = -0.97f;
    const float ROOM_WALL_CEILING_GAP = 0.04f;
    const float ROOM_INTERNAL_WALL_THICKNESS = 0.18f;

    // Office (-X), kitchen (center), restroom (+X).
    const float OFFICE_KITCHEN_WALL_CENTER_X = -3.45f;
    const float KITCHEN_RESTROOM_WALL_CENTER_X = 4.50f;

    // -------------------------------------------------
    // Arched openings from dining hall into the three rooms.
    // Hatch is now centered opposite the main entrance;
    // the kitchen doorway moves to the old hatch position.
    // -------------------------------------------------
    const float OFFICE_DOOR_CENTER_X = -5.55f;
    const float OFFICE_DOOR_HALF_WIDTH = 0.60f;
    const float OFFICE_DOOR_BOTTOM_Y = FLOOR_Y;
    const float OFFICE_DOOR_SPRING_Y = 1.55f;
    const float OFFICE_DOOR_ARCH_HEIGHT = 0.70f;

    const float KITCHEN_ROOM_DOOR_CENTER_X = 2.55f;
    const float KITCHEN_ROOM_DOOR_HALF_WIDTH = 0.70f;
    const float KITCHEN_ROOM_DOOR_BOTTOM_Y = FLOOR_Y;
    const float KITCHEN_ROOM_DOOR_SPRING_Y = 1.55f;
    const float KITCHEN_ROOM_DOOR_ARCH_HEIGHT = 0.80f;

    const float RESTROOM_DOOR_CENTER_X = 6.05f;
    const float RESTROOM_DOOR_HALF_WIDTH = 0.52f;
    const float RESTROOM_DOOR_BOTTOM_Y = FLOOR_Y;
    const float RESTROOM_DOOR_SPRING_Y = 1.50f;
    const float RESTROOM_DOOR_ARCH_HEIGHT = 0.68f;

    // -------------------------------------------------
    // Food pass-through opening, centered on X=0 so the
    // hatch and future cashier directly face the main door.
    // -------------------------------------------------
    const float KITCHEN_HATCH_CENTER_X = 0.0f;
    const float KITCHEN_HATCH_HALF_WIDTH = 0.75f;
    const float KITCHEN_HATCH_BOTTOM_Y = 1.20f;
    const float KITCHEN_HATCH_TOP_Y = 2.10f;
    const float KITCHEN_HATCH_SHELF_THICKNESS = 0.10f;
    const float KITCHEN_HATCH_SHELF_PROJECTION = 0.38f;

    // -------------------------------------------------
    // Rowboat-shaped cashier counter
    // The stern faces the kitchen pass-through (-Z),
    // while the pointed bow faces the main entrance (+Z).
    // -------------------------------------------------
    const float CASHIER_CENTER_X = 0.0f;
    const float CASHIER_STERN_Z = -0.97f;
    const float CASHIER_BOW_Z = 3.70f;
    const float CASHIER_BOTTOM_Y = 0.20f;
    const float CASHIER_WATERLINE_Y = 0.58f;
    const float CASHIER_SIDE_TOP_Y = 1.16f;
    const float CASHIER_RAIL_Y = 1.22f;
    const float CASHIER_RAIL_THICKNESS = 0.12f;
    const float CASHIER_INNER_FLOOR_Y = 0.66f;

    // -------------------------------------------------
    // Additional arched connection between the kitchen
    // and Mr. Krabs' office through their shared divider.
    // The opening is along the Z direction of that divider.
    // -------------------------------------------------
    const float KITCHEN_OFFICE_DOOR_CENTER_Z = -3.45f;
    const float KITCHEN_OFFICE_DOOR_HALF_WIDTH = 0.65f;
    const float KITCHEN_OFFICE_DOOR_BOTTOM_Y = FLOOR_Y;
    const float KITCHEN_OFFICE_DOOR_SPRING_Y = 1.52f;
    const float KITCHEN_OFFICE_DOOR_ARCH_HEIGHT = 0.72f;

    // -------------------------------------------------
    // Restroom side glazing replacement (+X).
    // IMPORTANT: Only the rectangular glass pane is replaced.
    // The wooden side arch/roof and the wooden foundation beam
    // remain visible and unchanged.
    // -------------------------------------------------
    const float RESTROOM_EXTERIOR_WALL_INNER_X = INNER_HALF_WIDTH;
    const float RESTROOM_EXTERIOR_WALL_OUTER_X = SIDE_ARCH_RIGHT_X1;
    const float RESTROOM_EXTERIOR_WALL_BACK_Z = ROOM_BACK_INNER_Z;
    const float RESTROOM_EXTERIOR_WALL_FRONT_Z = ROOM_PARTITION_FRONT_Z;
    const float RESTROOM_EXTERIOR_WALL_BOTTOM_Y = FRONT_BASE_Y;
    const float RESTROOM_EXTERIOR_WALL_TOP_Y = FRONT_TOP_Y;
}
