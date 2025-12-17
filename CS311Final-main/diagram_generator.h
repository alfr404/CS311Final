#ifndef DIAGRAM_GENERATOR_H
#define DIAGRAM_GENERATOR_H

#include "regex_to_nfa.h"
#include <string>

// Generates an HTML string containing a Mermaid.js diagram of the NFA
std::string generateMermaidHTML(const NFA& nfa);

#endif
