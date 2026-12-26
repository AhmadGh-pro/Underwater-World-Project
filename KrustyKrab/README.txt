Krusty Krab - Updated Rear Rooms and Dining Hall Layout
Visual Studio 2012 / C++98 / Legacy OpenGL
=====================================================

SUMMARY OF THIS REVISION
------------------------
1. The rear external kitchen door has been lowered and shifted slightly
   toward +X while staying inside the kitchen's width.
2. The dining hall is extended 50% along +Z only. The rear-room band and
   the metal room partition remain at their previous Z positions.
3. The roof barrel profile and side arches are stretched forward to match
   the enlarged dining hall; the back edge remains fixed.
4. The +X street-facing side of the restroom is closed with metalwall.bmp.
   The right-side glass begins only after the rear-room partition.
5. The dining-partition layout swaps the kitchen doorway and serving hatch:
   - Food pass-through hatch: centered at X = 0, opposite the main door.
   - Kitchen-to-dining doorway: moved to the former hatch position (+X).
6. Office, kitchen and restroom openings on the dining partition have arched
   tops instead of rectangular headers.
7. An additional arched opening connects the kitchen directly to Mr. Krabs'
   office through their shared divider.

ROOM ORDER WHEN ENTERING THROUGH THE MAIN DOOR (+Z)
---------------------------------------------------
- Left (-X): Mr. Krabs' office.
- Middle: kitchen.
- Right (+X): restroom.

DIMENSIONS / LAYOUT NOTES
------------------------
- The three rear rooms keep their previous approximate width and 4.60-unit
  rear-band depth.
- The dining hall clear depth is increased by 50% along +Z.
- The future cashier center is X = 0, aligned with the serving hatch and
  the main entrance.
- The rear external kitchen door is at X = +0.75, has a reduced total height
  of about 2.40 units, and remains inside the central kitchen room.

FILES
-----
The archive contains the complete restaurant source set, including:
  KrustyKrab.cpp / KrustyKrab.h
  RestaurantStructure.cpp / .h
  RestaurantRoof.cpp / .h
  RestaurantFacade.cpp / .h
  RestaurantInterior.cpp / .h
  RestaurantBackRooms.cpp / .h
  RestaurantDoor.cpp / .h
  RestaurantTextures.h
  WoodGeometry.cpp / .h
  KrustyKrabLayout.h

TEXTURES INCLUDED
-----------------
  Textures/restorant body/door.bmp
  Textures/restorant body/metalwall.bmp

OTHER EXISTING TEXTURES REQUIRED FROM YOUR PROJECT
-------------------------------------------------
  Textures\restorant body\roofWood.bmp
  Textures\restorant body\greenFloor.bmp
  Textures\restorant body\woodpilars.bmp

INSTALLATION
------------
1. Back up your current restaurant folder and KrustyKrab.cpp/.h.
2. Replace the matching files with the files in this archive.
3. Copy the included Textures folder into the project directory.
4. In Visual Studio 2012 use Project -> Add Existing Item and ensure all
   CPP files from the Restaurant folder are included exactly once.
5. Keep restaurant.Initialize() in InitGL(), after the OpenGL context exists.
6. Set the project's Working Directory to $(ProjectDir).

IMPORTANT
---------
The new room doors are arched walk-through openings (door leaves are not
added yet). The extra kitchen-office connection is also an open arched portal.
The kitchen pass-through shelf is centered at X=0; the cashier itself is not
part of this stage.

The code is written for C++98 / Visual Studio 2012. It has not been executed
inside the user's actual Visual Studio project; run Build and visually check
alignment before proceeding to cashier and furniture modelling.
