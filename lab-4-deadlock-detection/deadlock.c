#include <stdio.h>

#define NUM_PROCS 15
#define NUM_RES 15

static int processes_to_resources[NUM_PROCS][NUM_RES];
static int resource_holders[NUM_RES];

static int search_process(int start, int current, int visited[NUM_PROCS]);

static int search_resource(int start, int resource, int visited[NUM_PROCS])
{
    int holder = resource_holders[resource];

    if (holder == -1) {
        return 0;
    }


    if (holder == start) {
        printf("RESOURCE %d -> PROCESS %d\n", resource, holder);
        return 1;
    }

    if (search_process(start, holder, visited)) {
        printf("RESOURCE %d -> PROCESS %d\n", resource, holder);
        return 1;
    }

    return 0;
}

static int search_process(int start, int current, int visited[NUM_PROCS])
{
    int resource;

    if (visited[current]) {
        return 0;
    }
    visited[current] = 1;

    for (resource = 0; resource < NUM_RES; resource++) {
        if (processes_to_resources[current][resource] &&
            search_resource(start, resource, visited)) {
            printf("PROCESS %d -> RESOURCE %d\n", current, resource);
            return 1;
        }
    }

    return 0;
}

static int start_search(int start)
{
    int visited[NUM_PROCS] = {0};

    return search_process(start, start, visited);
}

static void acquire(int process, int resource)
{
    if (resource_holders[resource] == -1) {
        resource_holders[resource] = process;
    } else {
        processes_to_resources[process][resource] = 1;
    }
}

static int release(int process, int resource)
{
    int waiting_process;

    if (resource_holders[resource] != process) {
        return -1;
    }

    resource_holders[resource] = -1;
    for (waiting_process = 0; waiting_process < NUM_PROCS; waiting_process++) {
        if (processes_to_resources[waiting_process][resource]) {
            processes_to_resources[waiting_process][resource] = 0;
            resource_holders[resource] = waiting_process;
            return waiting_process;
        }
    }

    return -1;
}

int main(void)
{
    int process;
    int resource;
    int acquired_process;
    char action;
    int i;

    for (i = 0; i < NUM_RES; i++) {
        resource_holders[i] = -1;
    }

    while (scanf("%d %c %d", &process, &action, &resource) == 3) {
        if (process < 0 || process >= NUM_PROCS ||
            resource < 0 || resource >= NUM_RES) {
            continue;
        }

        if (action == 'a') {
            acquire(process, resource);
            if (start_search(process)) {
                return -1;
            }
        } else if (action == 'r') {
            acquired_process = release(process, resource);
            if (acquired_process != -1 && start_search(acquired_process)) {
                return -1;
            }
        }
    }

    return 0;
}