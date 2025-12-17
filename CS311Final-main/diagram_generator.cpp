#include "diagram_generator.h"
#include <sstream>
#include <set>
#include <queue>

std::string generateMermaidHTML(const NFA& nfa) {
    std::stringstream ss;
    ss << "<!DOCTYPE html>\n";
    ss << "<html>\n<head>\n";
    ss << "  <meta charset=\"utf-8\">\n";
    ss << "  <title>NFA State Diagram</title>\n";
    ss << "  <script src=\"https://cdn.jsdelivr.net/npm/mermaid/dist/mermaid.min.js\"></script>\n";
    ss << "  <script>mermaid.initialize({startOnLoad:true});</script>\n";
    ss << "  <style>\n";
    ss << "    body { font-family: sans-serif; background: #1e1e1e; color: #f0f0f0; }\n";
    ss << "    .mermaid { background: #1e1e1e; }\n";
    ss << "  </style>\n";
    ss << "</head>\n<body>\n";
    ss << "  <h2>State Diagram</h2>\n";
    ss << "  <div class=\"mermaid\">\n";
    ss << "    graph LR\n";
    
    // BFS to traverse and link states
    // NFA struct has vector<State> states.
    // Each state has a map<char, vector<int>> transitions.
    // We can just iterate linearly since we have all states in vector.
    
    // Define style for final states
    std::string finalStatesDef;
    
    for (size_t i = 0; i < nfa.states.size(); i++) {
        // Node definition: i((Label))
        // If symbol is empty, use S + index
        std::string label = nfa.states[i].symbol;
        if (label.empty()) label = "S" + std::to_string(i);
        
        // Mermaid id can't have spaces or special chars easily, use index `s_i`
        std::string nodeId = "s_" + std::to_string(i);
        
        ss << "    " << nodeId << "((" << label << "))\n";
        
        if (nfa.states[i].isFinal) {
            ss << "    style " << nodeId << " stroke:#0f0,stroke-width:4px\n";
        }
        if ((int)i == nfa.startState) {
             ss << "    style " << nodeId << " fill:#444,stroke:#fff,stroke-width:2px\n";
        }
        
        // Transitions
        for (auto const& [key, dests] : nfa.states[i].transitions) {
            std::string edgeLabel;
            if (key == '$') edgeLabel = "ε"; // epsilon
            else edgeLabel = std::string(1, key);
            
            for (int destIndex : dests) {
                 std::string destId = "s_" + std::to_string(destIndex);
                 ss << "    " << nodeId << " -->|\"" << edgeLabel << "\"| " << destId << "\n";
            }
        }
    }
    
    ss << "  </div>\n";
    ss << "</body>\n</html>\n";
    return ss.str();
}
