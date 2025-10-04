#include "cJSON.h"
#include <stdio.h>
#include <string.h>

// mkdir build & cd build
// cmake .. -G "MinGW Makefiles"
// cmake --build .

typedef struct
{
    char *name;
    int health;
    float x, y;
} Player;

char *serializePlayerToJSON(Player *p)
{
    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "name", p->name);
    cJSON_AddNumberToObject(root, "health", p->health);
    cJSON_AddNumberToObject(root, "x-pos", p->x);
    cJSON_AddNumberToObject(root, "y-pos", p->y);
    // char *json_str = cJSON_PrintUnformatted(root);
    char *json_str = cJSON_Print(root); // prettier format
    cJSON_Delete(root);
    return json_str;
}

void exportJSON(char *json)
{
    FILE *file = fopen("to.json", "w");
    if (!file)
    {
        fclose(file);
        return;
    }
    fprintf(file, "%s", json);
    fclose(file);
}

void exportToBytes(Player *data, unsigned char *str)
{
    memcpy(str, data, sizeof(data));
}

int main()
{
    Player p = {"ZOZIN", 100, 0, 0};
    char *json = serializePlayerToJSON(&p);
    if (json)
    {
        printf("\n%s\n\n", json);
        exportJSON(json);
    }
    else
    {
        fprintf(stderr, "operation failed.", json);
    }
    return 0;
}