#include "trace.h"

void funcB() {
    TRACE_SCOPE();
}

void funcA() {
    TRACE_SCOPE();
    funcB();
}

int main() {
    TRACE_SCOPE();
    funcA();
    return 0;
}