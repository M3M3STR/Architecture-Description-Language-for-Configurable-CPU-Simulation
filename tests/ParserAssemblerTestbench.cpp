#include <iostream>
#include <string>
#include <print>
#include "ADL/ParserADL.h"
#include "ADL/ADLSemanticAnalyzer.h"
#include "ASM/ParserASM.h"
#include "ASM/Assembler.h"

int main()
{
    
    std::string sourceADL = R"(
        architecture BigCPU {
            registers {
                16 { r0 r1 r2 r3 }
                32 { r4 r5 r6 r7 }
                64 { acc sp }
            }
            memory 1024

            format RRR {
                op opcode [3:0]
                rd reg_dest [7:4]
                rs1 reg_src [11:8]
                rs2 reg_src [15:12]
            }
            format RRRS {
                op opcode [3:0]
                rs2 reg_src [7:4]
                rs1 reg_src [11:8]
                rd reg_dest [15:12]
            }
            format RRI {
                op opcode [3:0]
                rd reg_dest [7:4]
                rs1 reg_src [11:8]
                imm imm_unsigned [19:12]
            }
            format RI {
                op opcode [3:0]
                rd reg_dest [7:4]
                imm imm_unsigned [15:8]
            }
            format RR {
                op opcode [3:0]
                rd reg_dest [7:4]
                rs1 reg_src [11:8]
            }
            format R {
                op opcode [3:0]
                rs1 reg_src [7:4]
            }
            format N {
                op opcode [3:0]
            }
            format HI {
                op opcode [63:60]
                rd reg_dest [59:56]
                imm imm_unsigned [15:0]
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
                    rd = rs1 + rs2;
                }
            }
            instruction sub {
                opcode 2
                format RRRS
                operands {
                    rd register output
                    rs1 register input
                    rs2 register input
                }
                behavior {
                    rd = rs1 - rs2;
                }
            }
            instruction addi {
                opcode 3
                format RRI
                operands {
                    rd register output
                    rs1 register input
                    imm immediate input
                }
                behavior {
                    rd = rs1 + imm;
                }
            }
            instruction li {
                opcode 4
                format RI
                operands {
                    rd register output
                    imm immediate input
                }
                behavior {
                    rd = imm;
                }
            }
            instruction mov {
                opcode 5
                format RR
                operands {
                    rd register output
                    rs1 register input
                }
                behavior {
                    rd = rs1;
                }
            }
            instruction push {
                opcode 6
                format R
                operands {
                    rs1 register input
                }
                behavior {
                }
            }
            instruction nop {
                opcode 7
                format N
                operands {
                }
                behavior {
                }
            }
            instruction lui {
                opcode 8
                format HI
                operands {
                    rd register output
                    imm immediate input
                }
                behavior {
                    rd = imm;
                }
            }
            instruction subi {
                opcode 9
                format RRI
                operands {
                    rs1 register input
                    rd register output
                    imm immediate input
                }
                behavior {
                    rd = rs1 - imm;
                }
            }
        }
    )";

    std::string sourceASM = R"(
        add r1, r2, r3
        add sp, acc, r0

        # a full line comment
        sub r1, r2, r3
        addi r4, r5, 200
        subi r1, r2, 5     # operands are declared in a different order
        li r6, 255
        li r0, 0
        mov acc, sp
        push r7
        nop
        lui r3, 65535      # uses the top bits of the 64 bit word
    )";

    ParserADL parserADL;
	
    std::expected<IntermediateModel, std::vector<SyntaxError>> adlResult = parserADL.parseFromString(sourceADL);
    if (!adlResult)
    {
        std::cerr << "Failed to parse ADL: " << std::endl;

        for (const auto& error : adlResult.error())
        {
            std::cerr
                << "Line " << error.line
                << ", Column " << error.column
                << ": " << error.msg << '\n';
        }

        return 1;
    }
    IntermediateModel cpu = adlResult.value();
    cpu.printIntermediateModel();


    ADLSemanticAnalyzer adl_analyzer(cpu);
    
	std::expected<bool, std::vector<std::string>> semanticResult = adl_analyzer.analyze();

	if (!semanticResult) {
		std::cerr << "Semantic analysis failed with the following errors:\n";
		for (const auto& error : semanticResult.error()) {
			std::cerr << "  - " << error << '\n';
		}
		return 1;
	}
	else {
		std::cout << "Semantic analysis passed successfully.\n";
	}

    Register test = Register();

    std::cout << "Test Register Name: " << test.name << ", Bit Width: " << test.bit_width << ", Number: " << test.number << "\n" << std::endl;;


	ParserASM parserASM;

    // parse the ASM 
    std::expected<std::vector<ParsedInstruction>, std::vector<SyntaxError>> asmResult = parserASM.parseFromString(sourceASM);
    if (!asmResult)
    {
        std::cerr << "Failed to parse ASM: " << std::endl;

        for (const auto& error : asmResult.error())
        {
            std::cerr << "Line " << error.line
                << ", Column " << error.column
                << ": " << error.msg << '\n';
        }

        return 1;
    }
    std::vector<ParsedInstruction> asmInstructions = asmResult.value();

    // run the assembler
    std::cout << "\nassembler test:\n";
    std::vector<uint64_t> machine_code = Assembler::assemble(asmInstructions, cpu);
    std::cout << "Machine Code size: " << machine_code.size() << "\n";

    return 0;
}