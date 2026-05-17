#include "test_framework.h"
#include "vm.h"

void runVMTests() {
    VM vm;
    InterpretResult result = vm.interpret("var a = 2 + 3;");
    ASSERT(result == InterpretResult::OK, "VM should run successfully");
    
    result = vm.interpret("var x = 10; if (x > 5) { x = x * 2; }");
    ASSERT(result == InterpretResult::OK, "Control flow should run successfully");
}
