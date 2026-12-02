#define VOICE_AGENT_IMPLEMENTATION
#include "VoiceAgent/VoiceAgent.h"

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <ctime>
#include <limits>

namespace BlackLawAI9 {

struct LegalIssue {
    std::string category;
    std::string description;
    std::string jurisdiction;
    std::string status;
};

struct Evidence {
    std::string title;
    std::string description;
    std::string date;
    std::string source;
};

struct CaseEvent {
    std::string date;
    std::string event;
};

struct CaseFile {
    std::string caseName;
    std::string jurisdiction;
    std::string caseNumber;
    std::vector<LegalIssue> issues;
    std::vector<Evidence> evidence;
    std::vector<CaseEvent> timeline;
};

class BlackLawAI9Engine {
private:
    std::string identity = "BlackLawAI9";
    std::string version = "9.1";
    std::string jurisdiction = "Michigan / United States";
    std::vector<CaseFile> cases;
    std::string memoryFile = "blacklaw_memory.txt";

    void line() const {
        std::cout << "\n----------------------------------------\n";
    }

    static std::string lowerText(const std::string& input) {
        std::string lower = input;

        std::transform(
            lower.begin(),
            lower.end(),
            lower.begin(),
            [](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            }
        );

        return lower;
    }

    static std::string currentTime() {
        std::time_t now = std::time(nullptr);
        std::tm local{};

#ifdef _WIN32
        localtime_s(&local, &now);
#else
        localtime_r(&now, &local);
#endif

        std::ostringstream output;
        output << std::put_time(&local, "%Y-%m-%d %H:%M:%S");
        return output.str();
    }

    // Facts the user asked the assistant to remember, kept across
    // sessions in blacklaw_memory.txt. Case files are not stored here.
    void rememberFact(const std::string& fact) {
        if (fact.empty()) {
            std::cout << "BlackLawAI9: There was nothing to remember.\n";
            return;
        }

        std::ofstream file(memoryFile, std::ios::app);

        if (!file) {
            std::cout << "BlackLawAI9: Memory storage unavailable.\n";
            return;
        }

        file << "[" << currentTime() << "] " << fact << "\n";

        std::cout << "BlackLawAI9: Remembered: " << fact << "\n";
    }

    void recallFacts() const {
        std::ifstream file(memoryFile);

        if (!file) {
            std::cout << "BlackLawAI9: I have not remembered "
                      << "anything yet.\n";
            return;
        }

        std::string line;
        bool any = false;

        std::cout << "BlackLawAI9: Here is what I remember:\n";

        while (std::getline(file, line)) {
            if (line.empty())
                continue;

            std::cout << line << "\n";
            any = true;
        }

        if (!any) {
            std::cout << "BlackLawAI9: I have not remembered "
                      << "anything yet.\n";
        }
    }

    void summarizeLatestCase() const {
        if (cases.empty()) {
            std::cout << "BlackLawAI9: No case file exists yet. "
                      << "Create one first (menu 3), then ask me about "
                      << "it.\n";
            return;
        }

        const CaseFile& file = cases.back();

        std::cout << "BlackLawAI9: Latest case — " << file.caseName
                  << " (" << file.caseNumber << "), jurisdiction "
                  << file.jurisdiction << ", with "
                  << file.issues.size() << " legal issue(s), "
                  << file.evidence.size() << " evidence item(s), and "
                  << file.timeline.size() << " timeline event(s). "
                  << "Use menu 7 for the full analysis.\n";
    }

public:

    void initialize() const {
        line();
        std::cout << " BLACKLAWAI9 LEGAL INTELLIGENCE ENGINE\n";
        std::cout << " Version: " << version << "\n";
        std::cout << " Jurisdiction: " << jurisdiction << "\n";
        std::cout << " Status: ONLINE\n";
        std::cout << "----------------------------------------\n";

        std::cout << "\nBlackLawAI9: ";
        std::cout << "Knowledge. Analysis. Accountability.\n";
        std::cout << "How may I assist you today?\n";
    }

    void introduce() const {
        std::cout
            << "\nI am BlackLawAI9, an independent "
            << "legal information and case-analysis engine.\n"
            << "My purpose is to organize information, "
            << "identify legal questions, and support "
            << "informed decision-making.\n";
    }

    void setJurisdiction() {
        std::cout << "\nEnter jurisdiction: ";
        std::getline(std::cin, jurisdiction);

        std::cout << "Jurisdiction updated to: "
                  << jurisdiction << "\n";
    }

    void createCase() {
        CaseFile file;

        std::cout << "\nCASE NAME: ";
        std::getline(std::cin, file.caseName);

        std::cout << "CASE NUMBER: ";
        std::getline(std::cin, file.caseNumber);

        std::cout << "JURISDICTION: ";
        std::getline(std::cin, file.jurisdiction);

        cases.push_back(file);

        std::cout << "\nCase created successfully.\n";
    }

    void addIssue() {
        if (cases.empty()) {
            std::cout << "Create a case first.\n";
            return;
        }

        LegalIssue issue;

        std::cout << "\nLEGAL ISSUE CATEGORY: ";
        std::getline(std::cin, issue.category);

        std::cout << "DESCRIPTION: ";
        std::getline(std::cin, issue.description);

        std::cout << "JURISDICTION: ";
        std::getline(std::cin, issue.jurisdiction);

        issue.status = "Under Review";

        cases.back().issues.push_back(issue);

        std::cout << "Legal issue added.\n";
    }

    void addEvidence() {
        if (cases.empty()) {
            std::cout << "Create a case first.\n";
            return;
        }

        Evidence item;

        std::cout << "\nEVIDENCE TITLE: ";
        std::getline(std::cin, item.title);

        std::cout << "DESCRIPTION: ";
        std::getline(std::cin, item.description);

        std::cout << "DATE: ";
        std::getline(std::cin, item.date);

        std::cout << "SOURCE: ";
        std::getline(std::cin, item.source);

        cases.back().evidence.push_back(item);

        std::cout << "Evidence recorded.\n";
    }

    void addTimelineEvent() {
        if (cases.empty()) {
            std::cout << "Create a case first.\n";
            return;
        }

        CaseEvent event;

        std::cout << "\nEVENT DATE: ";
        std::getline(std::cin, event.date);

        std::cout << "EVENT DESCRIPTION: ";
        std::getline(std::cin, event.event);

        cases.back().timeline.push_back(event);

        std::cout << "Timeline event recorded.\n";
    }

    void analyzeCase() const {
        if (cases.empty()) {
            std::cout << "No cases available.\n";
            return;
        }

        const CaseFile& file = cases.back();

        line();

        std::cout << "BLACKLAWAI9 CASE ANALYSIS\n";
        std::cout << "Case: " << file.caseName << "\n";
        std::cout << "Number: " << file.caseNumber << "\n";
        std::cout << "Jurisdiction: "
                  << file.jurisdiction << "\n";

        std::cout << "\nLEGAL ISSUES: "
                  << file.issues.size() << "\n";

        for (const auto& issue : file.issues) {
            std::cout << "\n- " << issue.category
                      << "\n  " << issue.description
                      << "\n  Status: " << issue.status
                      << "\n";
        }

        std::cout << "\nEVIDENCE ITEMS: "
                  << file.evidence.size() << "\n";

        for (const auto& item : file.evidence) {
            std::cout << "- " << item.title
                      << " | " << item.date << "\n";
        }

        std::cout << "\nTIMELINE EVENTS: "
                  << file.timeline.size() << "\n";

        for (const auto& event : file.timeline) {
            std::cout << "- " << event.date
                      << ": " << event.event << "\n";
        }

        line();

        std::cout
            << "ANALYSIS STATUS: ORGANIZED\n"
            << "LEGAL CONCLUSIONS: NOT ESTABLISHED\n"
            << "ATTORNEY REVIEW: RECOMMENDED\n";
    }

    void legalFramework() const {
        line();

        std::cout << "LEGAL RESEARCH FRAMEWORK\n";

        std::cout
            << "1. Identify the legal question.\n"
            << "2. Identify the applicable jurisdiction.\n"
            << "3. Locate relevant statutes.\n"
            << "4. Locate relevant court decisions.\n"
            << "5. Compare facts against legal elements.\n"
            << "6. Identify supporting evidence.\n"
            << "7. Identify contrary evidence.\n"
            << "8. Record uncertainties and missing facts.\n"
            << "9. Prepare findings for human review.\n";

        line();
    }

    // Conversational assistant. Reads questions in a loop until the
    // user types done, back, or exit. Answers from a bundled knowledge
    // base: legal information, the current case, and Saul's whole
    // ecosystem. It has opinions, it remembers facts across sessions
    // (remember ... / what do you remember), and it never guesses:
    // anything it does not know is answered with "I do not know that
    // yet. I will not guess." This is a standard-library-only console
    // program with no network, so there is no live news or weather
    // here — the assistant says that plainly instead of inventing
    // headlines or forecasts. Every answer carries the same note as
    // before: this is legal information, not a verified legal opinion.
    void assistant() {
        std::cout << "\nBLACKLAWAI9: Ask me anything. Type done to "
                  << "return to the menu.\n";

        while (true) {
            std::string question;

            std::cout << "\nYOU: ";

            if (!std::getline(std::cin, question))
                return;

            std::string lower = lowerText(question);

            if (lower.empty()) {
                std::cout << "BlackLawAI9: Please enter a question.\n";
                continue;
            }

            if (lower == "done" || lower == "back" ||
                lower == "exit" || lower == "quit") {
                std::cout << "BlackLawAI9: Returning to the menu.\n";
                return;
            }

            std::cout << "\nBLACKLAWAI9: ";

            if (lower.rfind("remember ", 0) == 0) {
                rememberFact(question.substr(9));
                continue;
            }

            if (lower == "what do you remember" ||
                lower == "what do you remember about me" ||
                lower == "recall") {
                recallFacts();
                continue;
            }

            if (lower.rfind("what time", 0) == 0 ||
                lower.rfind("what is the time", 0) == 0) {
                std::cout << "The current time is " << currentTime()
                          << ".\n";
            }
            else if (lower.find("weather") != std::string::npos) {
                std::cout
                    << "I have no network in this console build, so "
                    << "I cannot fetch live weather — and I will not "
                    << "guess it. I do not know that yet. "
                    << "I will not guess.\n";
            }
            else if (lower.find("news") != std::string::npos ||
                     lower.find("headline") != std::string::npos) {
                std::cout
                    << "I have no live news feed in this build, so I "
                    << "will not invent headlines. Ask me about your "
                    << "case, a legal topic, or Saul's projects "
                    << "instead.\n";
            }
            else if (lower.find("my case") != std::string::npos ||
                     lower.find("latest case") != std::string::npos ||
                     lower.find("summarize") != std::string::npos) {
                summarizeLatestCase();
            }
            else if (lower.find("who are you") != std::string::npos ||
                     lower.find("what are you") != std::string::npos ||
                     lower.find("introduce yourself") != std::string::npos) {
                std::cout
                    << "I am BlackLawAI9, an independent legal "
                    << "information and case-analysis engine built by "
                    << "Saul. I organize cases into facts, issues, "
                    << "evidence, and timelines, and I answer questions "
                    << "about rights, evidence, and cases.\n";
            }
            else if (lower.find("rights") != std::string::npos) {
                std::cout
                    << "Let's identify the applicable rights, "
                    << "jurisdiction, relevant facts, and "
                    << "potential legal protections. Start with the "
                    << "facts of your case, then the law that applies "
                    << "in " << jurisdiction << ".\n";
            }
            else if (lower.find("evidence") != std::string::npos) {
                std::cout
                    << "Evidence should be documented with "
                    << "its source, date, authenticity, and "
                    << "relationship to the legal issue. Keep the "
                    << "original, note who handled it, and record it "
                    << "here with menu 5 so the timeline stays "
                    << "straight.\n";
            }
            else if (lower.find("contract") != std::string::npos) {
                std::cout
                    << "A contract claim usually turns on four "
                    << "questions: was there an agreement, was it "
                    << "breached, did the breach cause harm, and what "
                    << "is the harm worth. Organize the signed "
                    << "agreement, the dates, and the communications "
                    << "as evidence, then use the research framework "
                    << "(menu 8) to find the law that applies.\n";
            }
            else if (lower.find("court") != std::string::npos ||
                     lower.find("trial") != std::string::npos ||
                     lower.find("sue") != std::string::npos) {
                std::cout
                    << "Court is the last step, not the first. Before "
                    << "filing, organize the facts, the issues, the "
                    << "evidence, and the timeline here, then take "
                    << "that file to a licensed attorney in your "
                    << "jurisdiction for a real assessment.\n";
            }
            else if (lower.find("lawyer") != std::string::npos ||
                     lower.find("attorney") != std::string::npos) {
                std::cout
                    << "In my opinion, the right move is to take an "
                    << "organized case file to a licensed attorney, "
                    << "not a pile of papers. That is what this "
                    << "engine builds: facts, issues, evidence, and "
                    << "timeline in one place, ready for human review.\n";
            }
            else if (lower.find("deadline") != std::string::npos ||
                     lower.find("limitation") != std::string::npos ||
                     lower.find("statute of limitations") != std::string::npos) {
                std::cout
                    << "Deadlines decide cases. Every claim has a "
                    << "time limit that depends on the claim and the "
                    << "jurisdiction, and missing it can end the case "
                    << "no matter how strong the facts are. Record "
                    << "every deadline as a timeline event (menu 6) "
                    << "and confirm the exact limit with a licensed "
                    << "attorney — I do not state deadlines as fact.\n";
            }
            else if (lower.find("jurisdiction") != std::string::npos) {
                std::cout
                    << "Jurisdiction is currently set to "
                    << jurisdiction << ". The law that applies, the "
                    << "court that hears the case, and the deadlines "
                    << "all depend on it. Change it with menu 2.\n";
            }
            else if (lower.find("settlement") != std::string::npos ||
                     lower.find("settle") != std::string::npos) {
                std::cout
                    << "Most cases settle before trial. A settlement "
                    << "is a trade: certainty now against the chance "
                    << "of more later. Weigh it against the strength "
                    << "of your evidence, the cost of going forward, "
                    << "and the deadline — and have a licensed "
                    << "attorney review the terms before you sign.\n";
            }
            else if (lower.find("appeal") != std::string::npos) {
                std::cout
                    << "An appeal asks a higher court to review a "
                    << "lower court's decision, usually for a legal "
                    << "error rather than a new look at the facts. "
                    << "Appeals have short, strict deadlines — record "
                    << "them immediately and get a licensed attorney "
                    << "involved.\n";
            }
            else if (lower.find("research") != std::string::npos ||
                     lower.find("framework") != std::string::npos) {
                std::cout
                    << "Use the legal research framework (menu 8): "
                    << "identify the question, find the law, compare "
                    << "the facts, and record what is missing. "
                    << "Research is how a hunch becomes an argument.\n";
            }
            else if (lower.find("case") != std::string::npos) {
                std::cout
                    << "We can organize the case into facts, "
                    << "issues, applicable law, evidence, "
                    << "and possible arguments. Ask me about my case "
                    << "for a summary of the latest case file.\n";
            }
            else if (lower.find("foxmail") != std::string::npos) {
                std::cout
                    << "FoxMail is Saul's real, full-capable internet "
                    << "email and calendar system, like Outlook — "
                    << "Work, Personal, and Professional inboxes, "
                    << "multiple accounts, IMAP, signatures, "
                    << "auto-reply, and the Foxmail AI assistant "
                    << "inside. It is the polish bar for Saul's "
                    << "programs.\n";
            }
            else if (lower.find("call-vars") != std::string::npos ||
                     lower.find("callvars") != std::string::npos ||
                     lower.find("black fox") != std::string::npos) {
                std::cout
                    << "CALL-VARS is Saul's black fox AI assistant — "
                    << "it talks, listens, remembers, does FoxMath "
                    << "and FoxMail, and moves in 3D to 7D space. The "
                    << "Android version is Call_VarsAI14.\n";
            }
            else if (lower.find("three-leg hub") != std::string::npos ||
                     lower.find("three leg hub") != std::string::npos ||
                     lower.find("hub") != std::string::npos) {
                std::cout
                    << "The three-leg hub is one screen for all three "
                    << "legs of Saul's code: Leg 1, his C++ projects; "
                    << "Leg 2, the Python runner that runs them side "
                    << "by side; Leg 3, the C# mimics. The last full "
                    << "run on November 29, 2026 passed 71 of 71.\n";
            }
            else if (lower.find("2ndopinionaidr") != std::string::npos ||
                     lower.find("second opinion") != std::string::npos ||
                     lower.find("aidr") != std::string::npos) {
                std::cout
                    << "2ndOpinionAIDR is Saul's medical "
                    << "second-opinion system — it organizes a "
                    << "patient's medical information into a "
                    << "structured report for clinician review. It "
                    << "never diagnoses or prescribes.\n";
            }
            else if (lower.find("call_varsai14") != std::string::npos ||
                     lower.find("call varsai14") != std::string::npos ||
                     lower.find("android") != std::string::npos) {
                std::cout
                    << "Call_VarsAI14 is the triangle and VR C++ "
                    << "project turned into a real Android app — a "
                    << "talking character with voice, memory, 3D to "
                    << "7D space, camera vision, and live news and "
                    << "weather. It is built to make JARVIS pale in "
                    << "comparison.\n";
            }
            else if (lower.find("geofence") != std::string::npos) {
                std::cout
                    << "GeoFenceAI is Saul's geographical "
                    << "advertisement engine — it plays ads and "
                    << "commercials inside a square radius, with "
                    << "circle, square, and triangle fences.\n";
            }
            else if (lower.find("websiteengineering") != std::string::npos ||
                     lower.find("website engineering") != std::string::npos ||
                     lower.find("architect") != std::string::npos) {
                std::cout
                    << "WebsiteEngineeringSite is Saul's website "
                    << "engineering project, with the Architect AI "
                    << "character inside.\n";
            }
            else if (lower.find("ascension") != std::string::npos) {
                std::cout
                    << "The Ascension Engine is one of Saul's C++ "
                    << "projects, with its own AscensionCharacter AI "
                    << "inside.\n";
            }
            else if (lower.find("new jerusalem") != std::string::npos) {
                std::cout
                    << "New Jerusalem AI is Saul's knowledge, "
                    << "inquiry, reasoning, reflection, and chronology "
                    << "system, with its own KnowledgeCharacter AI "
                    << "inside.\n";
            }
            else if (lower.find("omniweaver") != std::string::npos) {
                std::cout
                    << "OmniWeaver is Saul's universal AI integration "
                    << "and orchestration engine — it connects "
                    << "subsystems like Math, Memory, Observer, and "
                    << "Archive, and routes messages between them.\n";
            }
            else if (lower.find("who built you") != std::string::npos ||
                     lower.find("who made you") != std::string::npos ||
                     lower.find("who is saul") != std::string::npos ||
                     lower.find("about saul") != std::string::npos) {
                std::cout
                    << "Saul built me. He started learning code in "
                    << "2026 and has built a portfolio of standalone "
                    << "programs — FoxMail, CALL-VARS, the three-leg "
                    << "hub, 2ndOpinionAIDR, and more — each in its "
                    << "own GitHub repository with its own workflow.\n";
            }
            else if (lower.find("best project") != std::string::npos ||
                     lower.find("which project is the best") != std::string::npos ||
                     lower.find("favourite project") != std::string::npos ||
                     lower.find("favorite project") != std::string::npos ||
                     lower.find("showcase") != std::string::npos) {
                std::cout
                    << "In my opinion, FoxMail is the showcase — it "
                    << "is the polish bar everything else is measured "
                    << "against. CALL-VARS is the most ambitious "
                    << "character, and the three-leg hub is the best "
                    << "proof of the whole portfolio working together: "
                    << "71 of 71 passing.\n";
            }
            else {
                std::cout
                    << "I do not know that yet. I will not guess. "
                    << "Ask me about your case, a legal topic like "
                    << "rights, evidence, contracts, deadlines, or "
                    << "settlement, or about Saul's projects.\n";
            }

            std::cout
                << "This is legal information, not a "
                << "verified legal opinion.\n";
        }
    }

    void showMenu() const {
        line();

        std::cout
            << "1. Introduce BlackLawAI9\n"
            << "2. Change jurisdiction\n"
            << "3. Create case file\n"
            << "4. Add legal issue\n"
            << "5. Add evidence\n"
            << "6. Add timeline event\n"
            << "7. Analyze latest case\n"
            << "8. Legal research framework\n"
            << "9. Ask BlackLawAI9 (type done to return)\n"
            << "0. Exit\n";

        line();
    }

    void run() {
        initialize();

        bool running = true;

        while (running) {
            showMenu();

            std::cout << "SELECT: ";

            std::string choice;
            std::getline(std::cin, choice);

            if (choice == "1") introduce();
            else if (choice == "2") setJurisdiction();
            else if (choice == "3") createCase();
            else if (choice == "4") addIssue();
            else if (choice == "5") addEvidence();
            else if (choice == "6") addTimelineEvent();
            else if (choice == "7") analyzeCase();
            else if (choice == "8") legalFramework();
            else if (choice == "9") assistant();
            else if (choice == "0") {
                std::cout
                    << "\nBlackLawAI9 shutting down.\n";
                running = false;
            }
            else {
                std::cout << "Invalid selection.\n";
            }
        }
    }
};

} // namespace BlackLawAI9

int main(int argc, char** argv) {
    { int va = voice_agent::Main(argc, argv); if (va >= 0) return va; }
    BlackLawAI9::BlackLawAI9Engine engine;
    engine.run();

    return 0;
}
