#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "frac_doublelinklist.h"

typedef struct point {
    float x, y, z;
} Point;

typedef struct Triangle {
    Point *point1, *point2, *point3;
} Triangle;

typedef struct mesh {
    DoublyList triangle_array;
} Mesh;

Point* createPoint(float x, float y, float z) {
    Point* p = (Point*)malloc(sizeof(Point));
    p->x = x; p->y = y; p->z = z;
    return p;
}

Triangle* createTriangle(Point* p1, Point* p2, Point* p3) {
    Triangle* t = (Triangle*)malloc(sizeof(Triangle));
    t->point1 = p1; t->point2 = p2; t->point3 = p3;
    return t;
}
void generateCube(Mesh* mesh, float cx, float cy, float cz, float size) {
    float half = size / 2.0f;

    // Her yüz için 2 üçgen tanımladım
    // Yüzler: back, front, bottom, top, right, left

    // Back face (cz - half)
    addBack(&mesh->triangle_array, createTriangle(
        createPoint(cx - half, cy - half, cz - half),
        createPoint(cx + half, cy - half, cz - half),
        createPoint(cx + half, cy + half, cz - half)
    ));
    addBack(&mesh->triangle_array, createTriangle(
        createPoint(cx - half, cy - half, cz - half),
        createPoint(cx + half, cy + half, cz - half),
        createPoint(cx - half, cy + half, cz - half)
    ));

    // Front face (cz + half)
    addBack(&mesh->triangle_array, createTriangle(
        createPoint(cx - half, cy - half, cz + half),
        createPoint(cx + half, cy + half, cz + half),
        createPoint(cx + half, cy - half, cz + half)
    ));
    addBack(&mesh->triangle_array, createTriangle(
        createPoint(cx - half, cy - half, cz + half),
        createPoint(cx - half, cy + half, cz + half),
        createPoint(cx + half, cy + half, cz + half)
    ));

    // Bottom face (cy - half)
    addBack(&mesh->triangle_array, createTriangle(
        createPoint(cx - half, cy - half, cz - half),
        createPoint(cx + half, cy - half, cz + half),
        createPoint(cx + half, cy - half, cz - half)
    ));
    addBack(&mesh->triangle_array, createTriangle(
        createPoint(cx - half, cy - half, cz - half),
        createPoint(cx - half, cy - half, cz + half),
        createPoint(cx + half, cy - half, cz + half)
    ));

    // Top face (cy + half)
    addBack(&mesh->triangle_array, createTriangle(
        createPoint(cx - half, cy + half, cz - half),
        createPoint(cx + half, cy + half, cz - half),
        createPoint(cx + half, cy + half, cz + half)
    ));
    addBack(&mesh->triangle_array, createTriangle(
        createPoint(cx - half, cy + half, cz - half),
        createPoint(cx + half, cy + half, cz + half),
        createPoint(cx - half, cy + half, cz + half)
    ));

    // Right face (cx + half)
    addBack(&mesh->triangle_array, createTriangle(
        createPoint(cx + half, cy - half, cz - half),
        createPoint(cx + half, cy - half, cz + half),
        createPoint(cx + half, cy + half, cz + half)
    ));
    addBack(&mesh->triangle_array, createTriangle(
        createPoint(cx + half, cy - half, cz - half),
        createPoint(cx + half, cy + half, cz + half),
        createPoint(cx + half, cy + half, cz - half)
    ));

    // Left face (cx - half)
    addBack(&mesh->triangle_array, createTriangle(
        createPoint(cx - half, cy - half, cz - half),
        createPoint(cx - half, cy + half, cz + half),
        createPoint(cx - half, cy - half, cz + half)
    ));
    addBack(&mesh->triangle_array, createTriangle(
        createPoint(cx - half, cy - half, cz - half),
        createPoint(cx - half, cy + half, cz - half),
        createPoint(cx - half, cy + half, cz + half)
    ));
}


void generateFractal(Mesh* mesh, float cx, float cy, float cz, float size, int depth) {
    if (depth < 0) return;

    generateCube(mesh, cx, cy, cz, size);

    if (depth == 0) return;

    float offset = size / 2.0f;
    float new_size = size / 2.0f;

    generateFractal(mesh, cx + offset, cy, cz, new_size, depth - 1); // +X
    generateFractal(mesh, cx - offset, cy, cz, new_size, depth - 1); // -X
    generateFractal(mesh, cx, cy + offset, cz, new_size, depth - 1); // +Y
    generateFractal(mesh, cx, cy - offset, cz, new_size, depth - 1); // -Y
    generateFractal(mesh, cx, cy, cz + offset, new_size, depth - 1); // +Z
    generateFractal(mesh, cx, cy, cz - offset, new_size, depth - 1); // -Z
}



void save_stl(const char* filename, Mesh* mesh) {
    FILE* f = fopen(filename, "w");
    if (!f) {
        perror("Error opening STL file");
        return;
    }
    fprintf(f, "solid fractal_cube\n");

    Node* node = mesh->triangle_array.head;
    while (node) {
        Triangle* t = node->data;
        fprintf(f, "facet normal 0 0 0\n");
        fprintf(f, "  outer loop\n");
        fprintf(f, "    vertex %f %f %f\n", t->point1->x, t->point1->y, t->point1->z);
        fprintf(f, "    vertex %f %f %f\n", t->point2->x, t->point2->y, t->point2->z);
        fprintf(f, "    vertex %f %f %f\n", t->point3->x, t->point3->y, t->point3->z);
        fprintf(f, "  endloop\n");
        fprintf(f, "endfacet\n");
        node = node->next;
    }
    fprintf(f, "endsolid fractal_cube\n");
    fclose(f);
}

void freeMesh(Mesh* mesh) {
    Node* node = mesh->triangle_array.head;
    while (node) {
        Triangle* t = node->data;
        if (t) {
            if (t->point1) free(t->point1);
            if (t->point2) free(t->point2);
            if (t->point3) free(t->point3);
            free(t);
        }

        Node* temp = node;
        node = node->next;
        free(temp);
    }

    mesh->triangle_array.head = NULL;
    mesh->triangle_array.tail = NULL;
    mesh->triangle_array.elemcount = 0;
}


int main() {
    while (1) {
        int option;
        printf("------------------------------------\n");
        printf("1- Cube Pattern\n");
        printf("2- Quit\n");
        printf("------------------------------------\n");
        printf("Please enter an action: ");
        scanf("%d", &option);

        if (option == 1) {
            int iteration;
            printf("Enter Iteration count: ");
            scanf("%d", &iteration);

            Mesh mesh;
            initDoublyList(&mesh.triangle_array);
            generateFractal(&mesh, 0.0f, 0.0f, 0.0f, 1.0f, iteration);
            save_stl("cube_result.stl", &mesh);
            freeMesh(&mesh);
            printf("STL file 'cube_result.stl' generated.\n");
            
        }
         else if (option == 2) {
            break;
        }

    }
    



    return 0;
}
