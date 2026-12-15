#include <print.h>

void  getLong(){
    long long ll1 = 65536 << 16; // 65536 为int类型，实际占用4字节，左移16位后仍然是int类型，结果为0。但是ll1是long long类型，占用8字节。
    long long ll2 = 65536LL << 16;
    long long ll3 = 65536ULL << 16;
    common::print_result("long long size", sizeof(ll1));
    common::print_result("long long value", ll1);
    common::print_result("long long size", sizeof(ll2));
    common::print_result("long long value", ll2);
    common::print_result("long long size", sizeof(ll3));
    common::print_result("long long value", ll3);
}