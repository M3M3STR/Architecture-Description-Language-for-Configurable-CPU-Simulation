#include "UI/Screens/SimulatorScreen.h"
#include "imgui.h"
#include <bitset>
#include <cinttypes>


ScreenRequest SimulatorScreen::draw() {
    ScreenRequest result = ScreenRequest::None;

    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);

    ImGui::Begin("Simulator", nullptr, window_flags);

    headerWidget(result);

    if (ImGui::BeginTable("VisualTable", 2, ImGuiTableFlags_BordersInnerV |ImGuiTableFlags_SizingStretchSame, ImVec2(0, 500))){
        ImGui::TableNextColumn(); CPUVisualizationWidget(result);
        //ImGui::TableNextColumn(); AssemblyWidget(result);
        ImGui::TableNextColumn(); UserWidget(result);
        ImGui::EndTable();
    }



    ControlCenterWidget(result);


    ImGui::End();

    return result;
}
//TODO find a way to let the width be the current screen width
void SimulatorScreen::headerWidget(ScreenRequest &result) {

    ImGui::BeginChild("headerWidget",  ImVec2(0, 25));

    if (ImGui::BeginTable("MyGridTable", 3, ImGuiTableFlags_Borders))
    {
        // Row 1
        ImGui::TableNextColumn(); ImGui::Text("Ricky Chat");
        ImGui::TableNextColumn();
        if (ImGui::Button("Start")) {
            // I will get
            // On success-> std::vector<ParsedInstruction>
            // On Failure-> std::vector<SyntaxError>

            std::cout << "editor text before parse: " << assembly_editor_.GetText() << std::endl;
            auto asm_result = asm_parser.parseFromString(assembly_editor_.GetText());


            if (asm_result) {
                std::cout << "parsing was successful" << std::endl;

                // assuming that the input is valid, there is no semantic error
                machineCode = Assembler::assemble(asm_result.value() ,context.model);


            }
            else {
                std::vector<SyntaxError> errorsList = asm_result.error();
                TextEditor::ErrorMarkers markers;

                for (auto error : errorsList) {
                    std::cout << "On Line: " << error.line << " there is an error: " << error.msg << std::endl;
                    markers.insert(std::make_pair<int, std::string>(error.line, std::move(error.msg)));
                }
                assembly_editor_.SetErrorMarkers(markers);
                std::cout << "parsing was not successful" << std::endl;
            }


        }
        ImGui::SameLine();

        ImGui::Button("Step");
        ImGui::SameLine();

        ImGui::Button("Restart");
        ImGui::SameLine();

        ImGui::TableNextColumn(); ImGui::Text("Processing");
        ImGui::SameLine();
        if (ImGui::Button("Back to Start")) {
            result = ScreenRequest::Start;
        }
        ImGui::EndTable();
    }
    //ImGui::Separator();

    ImGui::EndChild();
}

void SimulatorScreen::AssemblyWidget(ScreenRequest &result) {
    ImGui::BeginChild("AssemblyWidget", ImVec2(0, 500), ImGuiChildFlags_Borders);

    ImVec2 editorSize = ImGui::GetContentRegionAvail();
    editorSize.y = 480.0f;

    assembly_editor_.Render("##AssemblyEditor", editorSize );

    ImGui::EndChild();
}

void SimulatorScreen::UserWidget(ScreenRequest &result) {
    ImGui::BeginChild("AssemblyWidget", ImVec2(0, 500), ImGuiChildFlags_Borders);

    ImGuiTabBarFlags tab_bar_flags = ImGuiTabBarFlags_None;
    if (ImGui::BeginTabBar("MyTabBar", tab_bar_flags))
    {
        if (ImGui::BeginTabItem("Assembly"))
        {
            ImVec2 editorSize = ImGui::GetContentRegionAvail();
            editorSize.y = 480.0f;

            assembly_editor_.Render("##AssemblyEditor", editorSize );
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Registers"))
        {
            ImGui::Text("TODO Show registers");
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Memory"))
        {
            ImGui::Text("Todo Show memory");
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }


    ImGui::EndChild();
}

void SimulatorScreen::CPUVisualizationWidget(ScreenRequest &result) {
    ImGui::BeginChild("CPUVisualizationWidget", ImVec2(0, 55), ImGuiChildFlags_Borders);

    ImGui::Text("Vizualization widget TODO");

    ImGui::EndChild();
}

void SimulatorScreen::ControlCenterWidget(ScreenRequest &result) {
    ImGui::BeginChild("ControlCenterWidget",  ImVec2(0, 150), ImGuiChildFlags_Borders);
    renderMachineCode();
    ImGui::EndChild();
}

void SimulatorScreen::renderMachineCode()
{
    ImGui::Text("Assembled Machine Code");

    ImGui::Text("Instructions: %zu", machineCode.size());

    ImGui::Separator();

    ImGuiTableFlags flags =
        ImGuiTableFlags_Borders |
        ImGuiTableFlags_RowBg |
        ImGuiTableFlags_Resizable |
        ImGuiTableFlags_ScrollY;

    if (ImGui::BeginTable(
            "MachineCodeTable",
            4,
            flags,
            ImVec2(0, 250)))
    {
        ImGui::TableSetupColumn("Index");
        ImGui::TableSetupColumn("Hexadecimal");
        ImGui::TableSetupColumn("Binary");
        ImGui::TableSetupColumn("Decimal");

        ImGui::TableHeadersRow();

        for (size_t i = 0; i < machineCode.size(); i++)
        {
            uint64_t word = machineCode[i];

            std::string binary =
                std::bitset<16>(word).to_string();

            // Separate binary into groups of 4 bits
            for (int j = 12; j > 0; j -= 4)
            {
                binary.insert(j, " ");
            }

            ImGui::TableNextRow();

            // Index
            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%zu", i);

            // Hexadecimal
            ImGui::TableSetColumnIndex(1);
            ImGui::Text("0x%04" PRIX64, word);

            // Binary
            ImGui::TableSetColumnIndex(2);
            ImGui::TextUnformatted(binary.c_str());

            // Decimal
            ImGui::TableSetColumnIndex(3);
            ImGui::Text("%" PRIu64, word);
        }

        ImGui::EndTable();
    }
}