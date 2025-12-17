# System Process Explanation

This document explains **how the system works step-by-step** using simple, everyday language. It is designed to help you understand the internal logic behind each feature.

---

## 1. Regex to NFA (The Pattern Matcher)
**File location:** `regex_to_nfa.cpp`

**Goal:** Turn a text pattern (like `a*b`) into a "machine" that can recognize valid inputs.

**The Concept:** Think of this as building a **maze**. The pattern tells us how to build the walls and paths. To "match" a string, "water" flows through the maze. If water reaches the exit, it's a match.

**Step-by-Step Process:**
1.  **Reading the Formula**: The system first reads your regex pattern. It adds "invisible dots" between letters (e.g., `ab` becomes `a.b`) to understand that `a` comes *before* `b`.
2.  **Building Small Blocks**:
    *   For a letter `a`, it builds a tiny path: `(Start) -> a -> (End)`.
3.  **Gluing Blocks Together** (Thompson's Construction):
    *   **Concatenation (`ab`)**: Connect the end of `a`'s path to the start of `b`'s path. (Walk `a`, then walk `b`).
    *   **Union / OR (`a|b`)**: Create a split in the path. You can go left for `a` OR right for `b`.
    *   **Star (`a*`)**: Create a loop. You can go through `a` as many times as you want, or skip it entirely.
4.  **Running the Machine**: When you give it an input string, the system traces the path through states.
    *   **Strict Matching**: If the input finishes *exactly* when the path hits the "Accepting State" (Exit), the result is **ACCEPTED**. Otherwise, it is **REJECTED**.

---

## 2. Approximate Matching (The Fuzzy Finder)
**File location:** `approx_match.cpp`

**Goal:** Find a hidden pattern inside a long text, even if there are typos or mistakes.

**The Concept:** Imagine walking through the NFA maze, but you have **"Lives"** (Error Tolerance `k`).

**Step-by-Step Process:**
1.  **Start Everywhere**: Since the pattern could start *anywhere* in the text, the system tries to enter the maze at every single letter of your input text simultaneously.
2.  **Breadth-First Search (Exploring All Options)**: The system tracks thousands of "alternative timelines" at once.
3.  **Using "Lives"**:
    *   If the path expects 'A' but finds 'B', normally you die.
    *   Here, you can spend 1 Life to **Substitute** (pretend it was 'A').
    *   You can spend 1 Life to **Delete** (skip the bad character).
    *   You can spend 1 Life to **Insert** (pretend a missing character is there).
4.  **Verdict**: If *any* timeline reaches the Exit state with lives remaining (errors ≤ k), the result is **ACCEPTED**.

---

## 3. XML Validation (The Stack Checker)
**File location:** `xml_validator.cpp`

**Goal:** Ensure that computer code tags (like `<title>... </title>`) are balanced correctly.

**The Concept:** Think of a **Stack of Plates** in a cafeteria.

**Step-by-Step Process:**
1.  **Read Start Tag (`<A>`)**: When the system sees an opening tag, it writes the name "A" on a plate and places it on top of the stack.
2.  **Read Content**: It ignores regular text inside the tags.
3.  **Read End Tag (`</A>`)**: When it sees a closing tag, it looks at the **top plate** on the stack.
    *   **Match**: If the closing tag matches the top plate (e.g., `</A>` matches `<A>`), the tags cancel out. The system **removes (pops)** the plate.
    *   **Mismatch**: If the closing tag is `</B>` but the top plate is `<A>`, that's an error. The plates are mixed up.
4.  **Final Check**: After reading the whole file, if the stack is **empty** (no plates left), the XML is **Valid**. If plates are left over, something wasn't closed.

---

## 4. RNA Secondary Structure (The Folding Checker)
**File location:** `xml_validator.cpp`

**Goal:** Check if a generic strand of RNA (`AUGC...`) can fold onto itself properly.

**The Concept:** Think of **Magnets**. Some letters are attracted to others and stick together.

**Step-by-Step Process:**
1.  **The Stack**: We use the same "Stack of Plates" method as XML.
2.  **Reading Bases**: The system reads one letter at a time (A, G, C, or U).
3.  **Checking Attraction**: It compares the new letter with the one on top of the stack.
    *   **Valid Pairs**:
        *   **A pairs with U**
        *   **G pairs with C**
        *   **G pairs with U** (Wobble pair).
4.  **Action**:
    *   **Fold (Match)**: If the new letter attracts the top letter (e.g., top is 'A', new is 'U'), they "snap" together. The top letter is **removed** from the stack.
    *   **Wait (No Match)**: If they don't attract (e.g., 'A' and 'G'), the new letter is simply placed on top of the stack, waiting for a future match.
5.  **Final Check**: If the stack is empty at the end, perfectly folded. **ACCEPTED**.

---

## 5. State Diagram Visualization (The Artist)
**File location:** `diagram_generator.cpp`

**Goal:** Draw the "maze" (NFA) so you can see it with your eyes.

**The Concept:** Converting a **Blueprint** (Math Logic) into a **House** (Visual Picture). The system speaks "Mermaid", a special language that web browsers understand.

**Step-by-Step Process:**
1.  **Reading States:** The system looks at every "room" (State) in the NFA.
2.  **Writing Instructions:** It translates the connections into a text format:
    *   *System thought:* "State 0 connects to State 1 with letter 'a'."
    *   *Output:* `S0 -->|a| S1`
3.  **Styling:**
    *   **Start State:** It marks the entrance (S0) with a special style.
    *   **Final State:** It marks the exit with a double circle.
4.  **HTML Generation:** Finally, it wraps specific instructions in an HTML file (`diagram.html`).
5.  **Viewing:** When you open this file, the web browser reads the "Mermaid" instructions and draws the circles and arrows for you.

---

