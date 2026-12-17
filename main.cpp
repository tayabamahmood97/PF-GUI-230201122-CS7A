
#include "raylib.h"

const int SIZE = 24;
const int CELL = 18;
const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 760;

int art[24][24] = {0};
int colorCounts[9] = {0};

const char* colorNames[9] =
{
    "Background", "Outline", "Controller Grey",
    "Highlight", "Red Button", "Blue Button",
    "Yellow Button", "Green Button", "White"
};

// Create the pixel artwork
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
        for (int col = leftEdge[row]; col <= rightEdge[row]; col++)
        {
            if (col == leftEdge[row] || col == rightEdge[row] ||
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

    art[11][7] = 8;
    art[12][6] = 8;
    art[12][7] = 8;
    art[12][8] = 8;
    art[13][7] = 8;

    // Action buttons
    art[10][17] = 4;
    art[12][19] = 5;
    art[14][17] = 7;
    art[12][15] = 6;

    // Centre buttons
    art[15][11] = 8;
    art[15][13] = 8;
}

// Switch-based colour mapper
Color getPixelColor(int code)
{
    switch (code)
    {
        case 0: return Color{18, 22, 35, 255};
        case 1: return Color{20, 20, 25, 255};
        case 2: return Color{100, 110, 130, 255};
        case 3: return Color{190, 200, 215, 255};
        case 4: return RED;
        case 5: return BLUE;
        case 6: return YELLOW;
        case 7: return GREEN;
        case 8: return RAYWHITE;
        default: return BLACK;
    }
}

// Calculate colour counts dynamically
void countColors()
{
    for (int i = 0; i < 9; i++)
    {
        colorCounts[i] = 0;
    }

    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            int code = art[row][col];
            colorCounts[code]++;
        }
    }
}

// Draw a labelled panel
void drawPanel(int x, int y, int width, int height,
               const char* heading)
{
    DrawRectangle(x, y, width, height,
                  Color{28, 34, 50, 255});

    DrawRectangleLines(x, y, width, height,
                       Color{75, 90, 115, 255});

    DrawText(heading, x + 18, y + 12, 20, SKYBLUE);
}

int main()
{
    createArtwork();
    countColors();

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT,
               "Pixel Art Gallery");

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(Color{18, 22, 35, 255});

        // 1. OUTER FRAME
        DrawRectangleLines(15, 15, 1170, 730,
                           Color{100, 120, 150, 255});

        // 2. HEADER SECTION
        drawPanel(30, 30, 1140, 100,
                  "PIXEL ART GALLERY");

        DrawText("RETRO GAMING CONTROLLER",
                 390, 75, 25, RAYWHITE);

        DrawText("ORIGINAL PIXEL ART DESIGN",
                 440, 108, 14, LIGHTGRAY);

        // 3. LEFT PIXEL ART CANVAS
        drawPanel(30, 145, 490, 535,
                  "ARTWORK CANVAS");

        DrawRectangle(60, 185, 432, 432,
                      Color{35, 42, 60, 255});

        for (int row = 0; row < SIZE; row++)
        {
            for (int col = 0; col < SIZE; col++)
            {
                int x = 60 + col * CELL;
                int y = 185 + row * CELL;

                DrawRectangle(x, y, CELL, CELL,
                              getPixelColor(art[row][col]));

                DrawRectangleLines(x, y, CELL, CELL,
                                   Color{38, 44, 60, 255});
            }
        }

        DrawText("GRID SIZE: 24 x 24",
                 180, 635, 18, LIGHTGRAY);

        // 4. RIGHT COLOUR LEGEND AND STATISTICS
        drawPanel(540, 145, 630, 535,
                  "COLOUR LEGEND & STATISTICS");

        DrawText("COLOUR PALETTE",
                 565, 185, 18, RAYWHITE);

        DrawText("COUNT",
                 1040, 185, 16, SKYBLUE);

        for (int i = 0; i < 9; i++)
        {
            int y = 220 + i * 32;

            DrawRectangle(570, y, 24, 24,
                          getPixelColor(i));

            DrawRectangleLines(570, y, 24, 24,
                               RAYWHITE);

            DrawText(colorNames[i],
                     610, y + 3, 16, LIGHTGRAY);

            DrawText(TextFormat("%d", colorCounts[i]),
                     1055, y + 3, 17, RAYWHITE);
        }

        // Dynamic statistics
        int totalCells = SIZE * SIZE;
        int artworkPixels = totalCells - colorCounts[0];

        int colorsUsed = 0;

        for (int i = 0; i < 9; i++)
        {
            if (colorCounts[i] > 0)
            {
                colorsUsed++;
            }
        }

        DrawLine(565, 525, 1145, 525, SKYBLUE);

        DrawText("ARTWORK STATISTICS",
                 565, 540, 18, SKYBLUE);

        DrawText(TextFormat("Total Grid Cells: %d",
                            totalCells),
                 575, 575, 17, RAYWHITE);

        DrawText(TextFormat("Artwork Pixels: %d",
                            artworkPixels),
                 575, 605, 17, RAYWHITE);

        DrawText(TextFormat("Colours Used: %d",
                            colorsUsed),
                 575, 635, 17, RAYWHITE);

        // 5. STUDENT INFORMATION FOOTER
        DrawRectangle(30, 690, 1140, 45,
                      Color{28, 34, 50, 255});

        DrawRectangleLines(30, 690, 1140, 45,
                           Color{75, 90, 115, 255});

        DrawText("STUDENT INFORMATION",
                 48, 703, 18, SKYBLUE);

        DrawText("Tayaba Mahmood",
                 340, 703, 16, RAYWHITE);

        DrawText("230201122",
                 610, 703, 16, RAYWHITE);

        DrawText("CS7 A",
                 900, 703, 16, RAYWHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
