#pragma once

#include <math.h>

#include "SwingDoor.h"
#include "KrustyKrabLayout.h"

// =====================================================
// All doors of the restaurant. Each one opens by itself,
// and only when the camera stands in front of it.
// =====================================================
class RestaurantDoors
{
public:
    enum Name
    {
        MAIN, OFFICE, KITCHEN, RESTROOM, KITCHEN_OFFICE, BACK, STALL, COUNT
    };

    void Update(float deltaTime)
    {
        for (int i = 0; i < COUNT; i++)
            doors[i].Update(deltaTime);
    }

    float Angle(Name name) const { return doors[name].Angle(); }

    // Camera position and view direction in world coordinates.
    void ToggleNear(float x, float z, float viewX, float viewZ)
    {
        const float RANGE = 2.8f;       // how close you have to be
        const float partitionZ =
            (KrustyKrabLayout::ROOM_PARTITION_BACK_Z +
             KrustyKrabLayout::ROOM_PARTITION_FRONT_Z) * 0.5f;

        // Door centers inside the restaurant, in the order of Name.
        const float doorX[COUNT] =
        {
            0.0f,
            KrustyKrabLayout::OFFICE_DOOR_CENTER_X,
            KrustyKrabLayout::KITCHEN_ROOM_DOOR_CENTER_X,
            KrustyKrabLayout::RESTROOM_DOOR_CENTER_X,
            KrustyKrabLayout::OFFICE_KITCHEN_WALL_CENTER_X,
            KrustyKrabLayout::BACK_DOOR_CENTER_X,
            6.20f                       // toilet stall
        };
        const float doorZ[COUNT] =
        {
            KrustyKrabLayout::FRONT_GLASS_Z,
            partitionZ,
            partitionZ,
            partitionZ,
            KrustyKrabLayout::KITCHEN_OFFICE_DOOR_CENTER_Z,
            (KrustyKrabLayout::BACK_WALL_OUTER_Z +
             KrustyKrabLayout::BACK_WALL_INNER_Z) * 0.5f,
            -4.40f                      // toilet stall
        };

        // World position -> position inside the restaurant.
        const float localX = x - KrustyKrabLayout::WORLD_CENTER_X;
        const float localZ = z - KrustyKrabLayout::WORLD_CENTER_Z;
        const float viewLength = sqrtf(viewX * viewX + viewZ * viewZ);

        int nearest = -1;
        float best = RANGE;

        for (int i = 0; i < COUNT; i++)
        {
            const float dx = doorX[i] - localX;
            const float dz = doorZ[i] - localZ;
            const float distance = sqrtf(dx * dx + dz * dz);

            if (distance >= best)
                continue;

            // Ignore doors that are behind the camera.
            if (distance > 0.8f && viewLength > 0.001f &&
                (dx * viewX + dz * viewZ) / (distance * viewLength) < 0.3f)
                continue;

            best = distance;
            nearest = i;
        }

        if (nearest >= 0)
            doors[nearest].Toggle();
    }

private:
    SwingDoor doors[COUNT];
};
