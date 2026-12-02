#include <iostream>
#include <string>
#include <vector>
#include <expected>

#include "ADL/ParserADL.h"
#include "ASM/ParserASM.h"
#include "ASM/Assembler.h"

int tests_passed = 0;
int tests_failed = 0;

void check_answer(uint64_t actual_code, uint64_t expected_code, std::string test_name) {
    if (actual_code == expected_code) {
        std::cout << "[PASS] " << test_name << "\n";
        tests_passed++;
    } else {
        std::cout << "[FAIL] " << test_name << "\n";
        std::cout << "  Expected: 0x" << std::hex << expected_code << "\n";
        std::cout << "  Actual:   0x" << std::hex << actual_code << std::dec << "\n";
        tests_failed++;
    }
}

void run_test(std::string adl_source, std::string asm_source, uint64_t expected_code, std::string test_name) {
    ParserADL adl_parser;
    std::expected<IntermediateModel, std::vector<SyntaxError>> adl_result = adl_parser.parseFromString(adl_source);
    
    if (!adl_result) {
        std::cout << "[FAIL] ADL failed to parse in " << test_name << "\n";
        tests_failed++;
        return;
    }

    ParserASM asm_parser;
    std::expected<std::vector<ParsedInstruction>, std::vector<SyntaxError>> asm_result = asm_parser.parseFromString(asm_source);
    
    if (!asm_result) {
        std::cout << "[FAIL] ASM failed to parse in " << test_name << "\n";
        tests_failed++;
        return;
    }

    std::vector<uint64_t> machine_code = Assembler::assemble(asm_result.value(), adl_result.value());
    
    if (machine_code.size() == 0) {
        std::cout << "[FAIL] Assembler produced no output in " << test_name << "\n";
        tests_failed++;
        return;
    }

    check_answer(machine_code[0], expected_code, test_name);
}

// Test 1: Standard order
void test_standard_order() {
    std::string adl_source = R"(
        architecture TestCPU {
            registers {
                16 { r0 r1 r2 r3 r4 r5 }
            }
            memory 1024
            format RRR {
                op opcode [1:0]
                rd reg_dest [4:2]
                rs1 reg_src [7:5]
                rs2 reg_src [10:8]
            }
            instruction add {
                opcode 1
                format RRR
                operands {
                    rd register output
                    rs1 register input
                    rs2 register input
                }
                behavior {
                    rd = rs1;
                }
            }
        }
    )";

    std::string asm_source = "add r1, r2, r3\n";
    run_test(adl_source, asm_source, 0x345, "Test 1: Standard Order (add r1, r2, r3)");
}

// Test 2: Swapped order
void test_swapped_order() {
    std::string adl_source = R"(
        architecture TestCPU {
            registers {
                16 { r0 r1 r2 r3 r4 r5 }
            }
            memory 1024
            format RRR {
                op opcode [1:0]
                rs2 reg_src [4:2]
                rs1 reg_src [7:5]
                rd reg_dest [10:8]
            }
            instruction add {
                opcode 1
                format RRR
                operands {
                    rd register output
                    rs1 register input
                    rs2 register input
                }
                behavior {
                    rd = rs1;
                }
            }
        }
    )";

    std::string asm_source = "add r1, r2, r3\n";
    run_test(adl_source, asm_source, 0x14d, "Test 2: Swapped Order (add r1, r2, r3)");
}

// Test 3: Immediate value
void test_immediate_value() {
    std::string adl_source = R"(
        architecture TestCPU {
            registers {
                16 { r0 r1 r2 r3 }
            }
            memory 1024
            format II {
                op opcode [1:0]
                imm imm_unsigned [7:2]
            }
            instruction load {
                opcode 2
                format II
                operands {
                    imm immediate input
                }
                behavior {
                    r0 = imm;
                }
            }
        }
    )";

    std::string asm_source = "load 10\n";
    run_test(adl_source, asm_source, 0x2a, "Test 3: Immediate Value (load 10)");
}

// Test 4: Dynamic register names
void test_dynamic_registers() {
    std::string adl_source = R"(
        architecture TestCPU {
            registers {
                32 { rax rbx rcx rdx }
            }
            memory 1024
            format RR {
                op opcode [1:0]
                rd reg_dest [4:2]
                rs1 reg_src [7:5]
            }
            instruction mov {
                opcode 3
                format RR
                operands {
                    rd register output
                    rs1 register input
                }
                behavior {
                    rd = rs1;
                }
            }
        }
    )";

    std::string asm_source = "mov rbx, rax\n";
    run_test(adl_source, asm_source, 0x07, "Test 4: Dynamic Registers (mov rbx, rax)");
}

int main() {
    std::cout << "--- Running Assembler Testbench ---\n\n";
    
    test_standard_order();
    test_swapped_order();
    test_immediate_value();
    test_dynamic_registers();
    
    std::cout << "\n--- Results ---\n";
    std::cout << "Passed: " << tests_passed << "\n";
    std::cout << "Failed: " << tests_failed << "\n";
    
    if (tests_failed > 0) {
        return 1;
    }
    return 0;
}