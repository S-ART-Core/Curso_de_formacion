#include <assert.h>
#include <stdio.h>

typedef struct {
    const char *name;
    int C, T, D;
    int rem;
    int next_rel;
    int max_R;
} task_t;

int main(void)
{
    /* Conjunto B de RTOS03.01: tau1(2,5), tau2(3,10), tau3(3,20) */
    task_t tasks[3] = {
        {"tau1", 2, 5, 5, 0, 0, 0},
        {"tau2", 3, 10, 10, 0, 0, 0},
        {"tau3", 3, 20, 20, 0, 0, 0}
    };
    const int H = 20;
    for (int t = 0; t < H; ++t) {
        for (int i = 0; i < 3; ++i) {
            if (t == tasks[i].next_rel) {
                tasks[i].rem = tasks[i].C;
                tasks[i].next_rel += tasks[i].T;
            }
        }
        int run = -1;
        for (int i = 0; i < 3; ++i) {
            if ((run < 0) && (tasks[i].rem > 0)) {
                run = i;
            }
        }
        if (run >= 0) {
            tasks[run].rem--;
            if (tasks[run].rem == 0) {
                int rel = tasks[run].next_rel - tasks[run].T;
                int R = (t + 1) - rel;
                if (R > tasks[run].max_R) tasks[run].max_R = R;
            }
        }
    }
    assert(tasks[0].max_R == 2 && tasks[1].max_R == 5 && tasks[2].max_R == 10);
    printf("RTOS03.03 SIM PASS: max_R = [%d, %d, %d] ms (coincide con RTA exacto).\n",
           tasks[0].max_R, tasks[1].max_R, tasks[2].max_R);
    return 0;
}
