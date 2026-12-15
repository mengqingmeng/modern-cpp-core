#include <print.h>

void  getLong(){
    long long ll1 = 65536 << 16;
    long long ll2 = 65536LL << 16;
    long long ll3 = 65536ULL << 16;
    common::print_result("long long size", sizeof(ll1));
    common::print_result("long long value", ll1);
    common::print_result("long long size", sizeof(ll2));
    common::print_result("long long value", ll2);
    common::print_result("long long size", sizeof(ll3));
    common::print_result("long long value", ll3);
}