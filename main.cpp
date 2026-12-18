
#include "raylib.h"
#include <string>
using namespace std;

// ------------------------------------------
// CONSTANTS
// ------------------------------------------

const int SIZE = 24;
const int CELL = 18;

const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 760;

const int TOTAL_COLORS = 9;

// ------------------------------------------
// STUDENT AND PROJECT INFORMATION
// ------------------------------------------

string galleryTitle = "RETRO GAMING CONTROLLER";
string galleryTheme = "ORIGINAL PIXEL ART DESIGN";
string cardLabel = "CARD NO: 01";

string studentName = "Tayaba Mahmood";
string registrationNumber = "230201122";
string sectionName = "CS7 A";

// ------------------------------------------
// 2D ARRAY AND 1D ARRAYS
// ------------------------------------------

int art[24][24] = {0};
int colorCounts[9] = {0};

string colorNames[9] =
{
    "Background",
    "Outline",
    "Controller Grey",
    "Highlight",
    "Red Button",
    "Blue Button",
    "Yellow Button",
    "Green Button",
    "White"
};

// ------------------------------------------
// CREATE ORIGINAL PIXEL ART
// ------------------------------------------

void createArtwork()
{
    int leftEdge[24] =
    {
        -1,-1,-1,-1,-1,5,5,4,3,3,3,3,
        3,3,3,3,3,3,4,5,6,-1,-1,-1
    };

    int rightEdge[24] =
    {
        -1,-1,-1,-1,-1,18,18,19,20,20,20,20,
        20,20,20,20,20,20,19,18,17,-1,-1,-1
    };

    // Main controller body
    for (int row = 5; row <= 20; row++)
    {
        for (int col = leftEdge[row];
             col <= rightEdge[row]; col++)
        {
            if (col == leftEdge[row] ||
                col == rightEdge[row] ||
                row == 5 || row == 20)
            {
                art[row][col] = 1;
            }
            else
            {
                art[row][col] = 2;
            }
        }
    }

    // Top highlight
    for (int col = 8; col <= 15; col++)
    {
        art[7][col] = 3;
    }

    // D-pad
    for (int row = 10; row <= 15; row++)
    {
        for (int col = 5; col <= 9; col++)
        {
            if (col == 7 || row == 12)
            {
                art[row][col] = 1;
            }
        }
    }

    // White D-pad centre
    art[11][7] = 8;
    art[12][6] = 8;
    art[12][7] = 8;
    art[12][8] = 8;
    art[13][7] = 8;

    // Four action buttons
    art[10][17] = 4;
    art[12][19] = 5;
    art[14][17] = 7;
    art[12][15] = 6;

    // Centre buttons
    art[15][11] = 8;
    art[15][13] = 8;
}

// ------------------------------------------
// SWITCH-BASED COLOUR MAPPER
// ------------------------------------------

Color getPixelColor(int code)
{
    switch (code)
    {
        case 0:
            return Color{18, 22, 35, 255};

        case 1:
            return Color{20, 20, 25, 255};

        case 2:
            return Color{100, 110, 130, 255};

        case 3:
            return Color{190, 200, 215, 255};

        case 4:
            return RED;

        case 5:
            return BLUE;

        case 6:
            return YELLOW;

        case 7:
            return GREEN;

        case 8:
            return RAYWHITE;

        default:
            return BLACK;
    }
}

// ------------------------------------------
// DYNAMIC COLOUR COUNTING
// ------------------------------------------

void countColors()
{
    // Reset counts
    for (int i = 0; i < TOTAL_COLORS; i++)
    {
        colorCounts[i] = 0;
    }

    // Scan every cell in the 2D array
    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            int code = art[row][col];

            if (code >= 0 && code < TOTAL_COLORS)
            {
                colorCounts[code]++;
            }
        }
    }
}

// ------------------------------------------
// DRAW GUI PANEL
// ------------------------------------------

void drawPanel(int x, int y, int width, int height,
               string heading)
{
    DrawRectangle(
        x, y, width, height,
        Color{28, 34, 50, 255}
    );

    DrawRectangleLines(
        x, y, width, height,
        Color{75, 90, 115, 255}
    );

    DrawText(
        heading.c_str(),
        x + 18, y + 12, 20, SKYBLUE
    );
}

// ------------------------------------------
// MAIN FUNCTION
// ------------------------------------------

int main()
{
    // Generate artwork and calculate statistics
    createArtwork();
    countColors();

    // Initialize GUI window
    InitWindow(
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        "Pixel Art Gallery"
    );

    SetTargetFPS(60);

    // Main application loop
    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(Color{18, 22, 35, 255});

        // ----------------------------------
        // 1. OUTER FRAME
        // ----------------------------------

        DrawRectangleLines(
            15, 15, 1170, 730,
            Color{100, 120, 150, 255}
        );

        // ----------------------------------
        // 2. HEADER SECTION
        // ----------------------------------

        drawPanel(
            30, 30, 1140, 100,
            "PIXEL ART GALLERY"
        );

        DrawText(
            galleryTitle.c_str(),
            390, 75, 25, RAYWHITE
        );

        DrawText(
            galleryTheme.c_str(),
            440, 108, 14, LIGHTGRAY
        );

        // ----------------------------------
        // 3. LEFT PIXEL ART CANVAS
        // ----------------------------------

        drawPanel(
            30, 145, 490, 535,
            "ARTWORK CANVAS"
        );

        DrawRectangle(
            60, 185, 432, 432,
            Color{35, 42, 60, 255}
        );

        // Draw every pixel using nested loops
        for (int row = 0; row < SIZE; row++)
        {
            for (int col = 0; col < SIZE; col++)
            {
                int x = 60 + col * CELL;
                int y = 185 + row * CELL;

                DrawRectangle(
                    x, y, CELL, CELL,
                    getPixelColor(art[row][col])
                );

                DrawRectangleLines(
                    x, y, CELL, CELL,
                    Color{38, 44, 60, 255}
                );
            }
        }

        DrawText(
            "GRID SIZE: 24 x 24",
            180, 635, 18, LIGHTGRAY
        );

        // ----------------------------------
        // 4. RIGHT COLOUR LEGEND
        // ----------------------------------

        drawPanel(
            540, 145, 630, 535,
            "COLOUR LEGEND & STATISTICS"
        );

        DrawText(
            "COLOUR PALETTE",
            565, 185, 18, RAYWHITE
        );

        DrawText(
            "COUNT",
            1040, 185, 16, SKYBLUE
        );

        // Display palette and dynamic counts
        for (int i = 0; i < TOTAL_COLORS; i++)
        {
            int y = 220 + i * 32;

            DrawRectangle(
                570, y, 24, 24,
                getPixelColor(i)
            );

            DrawRectangleLines(
                570, y, 24, 24,
                RAYWHITE
            );

            DrawText(
                colorNames[i].c_str(),
                610, y + 3, 16, LIGHTGRAY
            );

            DrawText(
                TextFormat("%d", colorCounts[i]),
                1055, y + 3, 17, RAYWHITE
            );
        }

        // ----------------------------------
        // DYNAMIC ARTWORK STATISTICS
        // ----------------------------------

        int totalCells = SIZE * SIZE;

        int artworkPixels =
            totalCells - colorCounts[0];

        int colorsUsed = 0;

        for (int i = 0; i < TOTAL_COLORS; i++)
        {
            if (colorCounts[i] > 0)
            {
                colorsUsed++;
            }
        }

        DrawLine(
            565, 525, 1145, 525,
            SKYBLUE
        );

        DrawText(
            "ARTWORK STATISTICS",
            565, 540, 18, SKYBLUE
        );

        DrawText(
            TextFormat("Total Grid Cells: %d", totalCells),
            575, 575, 17, RAYWHITE
        );

        DrawText(
            TextFormat("Artwork Pixels: %d", artworkPixels),
            575, 605, 17, RAYWHITE
        );

        DrawText(
            TextFormat("Colours Used: %d", colorsUsed),
            575, 635, 17, RAYWHITE
        );

        // ----------------------------------
        // 5. STUDENT INFORMATION FOOTER
        // ----------------------------------

        DrawRectangle(
            30, 690, 1140, 45,
            Color{28, 34, 50, 255}
        );

        DrawRectangleLines(
            30, 690, 1140, 45,
            Color{75, 90, 115, 255}
        );

        DrawText(
            "STUDENT INFORMATION",
            48, 703, 18, SKYBLUE
        );

        DrawText(
            studentName.c_str(),
            310, 703, 16, RAYWHITE
        );

        DrawText(
            registrationNumber.c_str(),
            540, 703, 16, RAYWHITE
        );

        DrawText(
            sectionName.c_str(),
            760, 703, 16, RAYWHITE
        );

        DrawText(
            cardLabel.c_str(),
            970, 703, 16, SKYBLUE
        );

        EndDrawing();
    }

    // Close application safely
    CloseWindow();

    return 0;
}
