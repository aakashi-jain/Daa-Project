#ifndef PARKING_H
#define PARKING_H
#include <stddef.h>

#define MAX_SLOTS 500
#define MAX_REQUESTS 700
#define MAX_NODES (MAX_SLOTS + 1)
#define INF 1000000000
#define BENCH_RUNS 30

typedef struct {
    int id, node, price, occupied;
    char vehicle[24];
} ParkingSlot;

typedef struct {
    int id, max_price;
    char vehicle[24];
} BookingRequest;

typedef enum { NEAREST_FIRST = 1, CHEAPEST_FIRST = 2 } Strategy;

typedef struct {
    int allocated, waiting, eligible_unallocated;
    long long total_distance, total_revenue;
    double avg_runtime_ms;
    size_t estimated_memory_bytes;
    int correctness;
} RunStats;

void build_road_network(int slot_count, int graph[MAX_NODES][MAX_NODES]);
void dijkstra(int node_count, int graph[MAX_NODES][MAX_NODES], int source, int dist[MAX_NODES]);
void initialize_slots(ParkingSlot slots[], int count);
void initialize_requests(BookingRequest requests[], int count, int max_price);
RunStats run_allocation(ParkingSlot slots[], int slot_count, const BookingRequest requests[], int request_count, const int distances[], Strategy strategy);
int validate_allocation(const ParkingSlot slots[], int slot_count, const BookingRequest requests[], int request_count);
int export_csv(const char *path, const ParkingSlot slots[], int count);
int export_json(const char *path, const ParkingSlot slots[], int count);
void run_scenario(int slot_count, int request_count, const char *name);
void run_self_tests(void);
void run_benchmark(void);
void run_algorithm_lab(void);
#endif
