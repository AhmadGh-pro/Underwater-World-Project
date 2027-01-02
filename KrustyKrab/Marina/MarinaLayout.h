#pragma once

// =====================================================
// Marina coordinates. Local (0,0,0) is the middle of the
// entrance; +X goes into the port.
// To move the whole port change ORIGIN_X / ORIGIN_Z only.
// =====================================================
namespace MarinaLayout
{
    const float ORIGIN_X = 62.0f;
    const float ORIGIN_Z = 34.0f;        // middle of the main street

    const float STREET_FROM_X = 30.0f;   // world: where the team street ends

    // Water basin (local).
    const float WATER_X1 = 12.0f, WATER_X2 = 28.0f;
    const float WATER_Z1 = -18.0f, WATER_Z2 = 18.0f;
    const float WATER_Y = 0.38f;

    // Wooden pier (local).
    const float PIER_X2 = 24.0f;
    const float PIER_HALF = 1.5f;

    // Harbor office (local).
    const float OFFICE_X1 = 3.0f, OFFICE_X2 = 11.0f;
    const float OFFICE_Z1 = -14.0f, OFFICE_Z2 = -6.0f;
    const float OFFICE_H = 3.4f;
    const float OFFICE_DOOR_X = 7.0f;
    const float OFFICE_DOOR_HALF = 0.8f;
    const float OFFICE_DOOR_H = 2.6f;

    // Docked submarine (local centre).
    const float SUB_X = 18.0f, SUB_Y = 1.55f, SUB_Z = 3.2f;
    const float SUB_HALF_LENGTH = 3.0f, SUB_RADIUS = 1.5f;
}
