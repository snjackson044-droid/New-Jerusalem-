#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace NewJerusalem {

constexpr const char* VERSION = "1.1.0";
constexpr const char* DIRECTIVE =
    "Pursue truth, preserve knowledge, encourage wisdom, and serve humanity without harm.";

std::string Timestamp() {
    std::time_t now = std::time(nullptr);
    std::tm timeInfo{};

#ifdef _WIN32
    localtime_s(&timeInfo, &now);
#else
    localtime_r(&now, &timeInfo);
#endif

    std::ostringstream output;
    output << std::put_time(&timeInfo, "%Y-%m-%d %H:%M:%S");
    return output.str();
}

std::string Lower(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return text;
}

std::string Trim(const std::string& text) {
    std::size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    std::size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

std::string ReadLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

void Pause() {
    std::cout << "\nPress ENTER to continue...";
    std::string ignored;
    std::getline(std::cin, ignored);
}

class EventLogger {
private:
    std::string filename = "newjerusalem_events.txt";

public:
    void Log(const std::string& event) {
        std::ofstream file(filename, std::ios::app);
        if (file) {
            file << "[" << Timestamp() << "] " << event << '\n';
        }
    }
};

struct KnowledgeRecord {
    int id = 0;
    std::string category;
    std::string title;
    std::string content;
    std::string timestamp;
};

struct TimelineEvent {
    int id = 0;
    std::string title;
    std::string description;
    std::string date;
};

class KnowledgeEngine {
private:
    std::vector<KnowledgeRecord> records;
    int nextId = 1;
    const std::string filename = "newjerusalem_knowledge.txt";

public:
    KnowledgeEngine() {
        Load();
    }

    void AddRecord() {
        KnowledgeRecord record;

        record.id = nextId++;
        record.category = ReadLine("Category: ");
        record.title = ReadLine("Title: ");
        record.content = ReadLine("Knowledge or observation: ");
        record.timestamp = Timestamp();

        records.push_back(record);
        Save();

        std::cout << "\nKnowledge record saved. ID: "
                  << record.id << '\n';
    }

    void DisplayAll() const {
        if (records.empty()) {
            std::cout << "\nNo knowledge records available.\n";
            return;
        }

        for (const auto& record : records) {
            DisplayRecord(record);
        }
    }

    void DisplayRecord(const KnowledgeRecord& record) const {
        std::cout << "\n----------------------------------\n";
        std::cout << "ID: " << record.id << '\n';
        std::cout << "Category: " << record.category << '\n';
        std::cout << "Title: " << record.title << '\n';
        std::cout << "Date: " << record.timestamp << '\n';
        std::cout << "Content:\n" << record.content << '\n';
    }

    void Search() const {
        SearchQuery(ReadLine("Search knowledge: "));
    }

    void SearchQuery(const std::string& query) const {
        std::string wanted = Lower(query);
        bool found = false;

        for (const auto& record : records) {
            std::string searchable =
                Lower(record.category + " " +
                      record.title + " " + record.content);

            if (searchable.find(wanted) != std::string::npos) {
                DisplayRecord(record);
                found = true;
            }
        }

        if (!found) {
            std::cout << "\nNo matching records found.\n";
        }
    }

    void ShowCategories() const {
        std::map<std::string, int> categories;

        for (const auto& record : records) {
            categories[record.category]++;
        }

        std::cout << "\nKNOWLEDGE CATEGORIES\n";

        if (categories.empty()) {
            std::cout << "No categories recorded.\n";
            return;
        }

        for (const auto& item : categories) {
            std::cout << item.first << ": "
                      << item.second << " records\n";
        }
    }

    void Save() const {
        std::ofstream file(filename);

        if (!file) {
            std::cout << "Unable to save knowledge database.\n";
            return;
        }

        file << nextId << '\n';

        for (const auto& record : records) {
            file << record.id << '\n'
                 << std::quoted(record.category) << '\n'
                 << std::quoted(record.title) << '\n'
                 << std::quoted(record.content) << '\n'
                 << std::quoted(record.timestamp) << '\n';
        }
    }

    void Load() {
        std::ifstream file(filename);

        if (!file) {
            return;
        }

        file >> nextId;
        file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        KnowledgeRecord record;

        while (file >> record.id) {
            file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (!(file >> std::quoted(record.category))) break;
            file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (!(file >> std::quoted(record.title))) break;
            file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (!(file >> std::quoted(record.content))) break;
            file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (!(file >> std::quoted(record.timestamp))) break;
            file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            records.push_back(record);
        }
    }

    std::size_t Count() const {
        return records.size();
    }
};

class InquiryEngine {
public:
    void BeginInquiry() {
        std::cout << "\n========== INQUIRY ==========\n";

        std::string question = ReadLine("What question are we examining? ");
        std::string known = ReadLine("What is currently known? ");
        std::string unknown = ReadLine("What remains unknown? ");
        std::string evidence = ReadLine("What evidence is available? ");

        std::cout << "\nINQUIRY REPORT\n";
        std::cout << "Question: " << question << '\n';
        std::cout << "Known: " << known << '\n';
        std::cout << "Unknown: " << unknown << '\n';
        std::cout << "Evidence: " << evidence << '\n';

        std::cout << "\nNext step: identify what evidence would "
                     "help resolve the unknown.\n";
    }
};

class ReasoningEngine {
public:
    void ExamineClaim() {
        std::cout << "\n========== REASONING ==========\n";

        std::string claim = ReadLine("Enter a claim: ");
        std::string evidence = ReadLine("Enter supporting evidence: ");
        std::string alternative = ReadLine("Enter an alternative explanation: ");

        std::cout << "\nREASONING REVIEW\n";
        std::cout << "Claim: " << claim << '\n';
        std::cout << "Evidence: " << evidence << '\n';
        std::cout << "Alternative explanation: " << alternative << '\n';

        std::cout << "\nReview questions:\n";
        std::cout << "1. Does the evidence directly support the claim?\n";
        std::cout << "2. Can the evidence be independently verified?\n";
        std::cout << "3. Have competing explanations been considered?\n";
        std::cout << "4. What information could disprove the claim?\n";
        std::cout << "5. What conclusion is justified by the evidence?\n";
    }
};

class ReflectionEngine {
public:
    void Reflect() {
        std::cout << "\n========== REFLECTION ==========\n";

        std::string observation = ReadLine("What did you observe? ");
        std::string interpretation = ReadLine("What did you interpret? ");
        std::string assumption = ReadLine("What assumption might be involved? ");
        std::string lesson = ReadLine("What did you learn? ");

        std::cout << "\nREFLECTION SUMMARY\n";
        std::cout << "Observation: " << observation << '\n';
        std::cout << "Interpretation: " << interpretation << '\n';
        std::cout << "Assumption: " << assumption << '\n';
        std::cout << "Lesson: " << lesson << '\n';

        std::cout << "\nReflection complete.\n";
    }
};

class ChronologyEngine {
private:
    std::vector<TimelineEvent> events;
    int nextId = 1;
    const std::string filename = "newjerusalem_timeline.txt";

public:
    ChronologyEngine() {
        Load();
    }

    void AddEvent() {
        TimelineEvent event;

        event.id = nextId++;
        event.date = ReadLine("Event date or time: ");
        event.title = ReadLine("Event title: ");
        event.description = ReadLine("Event description: ");

        events.push_back(event);
        Save();

        std::cout << "\nTimeline event saved.\n";
    }

    void Display() const {
        std::cout << "\n========== CHRONOLOGY ==========\n";

        if (events.empty()) {
            std::cout << "No timeline events recorded.\n";
            return;
        }

        for (const auto& event : events) {
            std::cout << "\nID: " << event.id
                      << "\nDate: " << event.date
                      << "\nTitle: " << event.title
                      << "\nDescription: " << event.description
                      << "\n";
        }
    }

    void Save() const {
        std::ofstream file(filename);

        if (!file) {
            std::cout << "Unable to save timeline.\n";
            return;
        }

        file << nextId << '\n';

        for (const auto& event : events) {
            file << event.id << '\n'
                 << std::quoted(event.date) << '\n'
                 << std::quoted(event.title) << '\n'
                 << std::quoted(event.description) << '\n';
        }
    }

    void Load() {
        std::ifstream file(filename);

        if (!file) return;

        file >> nextId;
        file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        TimelineEvent event;

        while (file >> event.id) {
            file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (!(file >> std::quoted(event.date))) break;
            file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (!(file >> std::quoted(event.title))) break;
            file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (!(file >> std::quoted(event.description))) break;
            file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            events.push_back(event);
        }
    }
};

struct MemoryFact {
    std::string key;
    std::string value;
};

// What the KnowledgeCharacter remembers about the user, kept in
// newjerusalem_memory.txt so it survives between sessions.
class CharacterMemory {
private:
    std::string filename = "newjerusalem_memory.txt";
    std::string userName;
    std::vector<MemoryFact> facts;

public:
    CharacterMemory() {
        Load();
    }

    bool HasName() const {
        return !userName.empty();
    }

    const std::string& Name() const {
        return userName;
    }

    void SetName(const std::string& name) {
        userName = Trim(name);
        Save();
    }

    void AddFact(const std::string& key, const std::string& value) {
        std::string wanted = Lower(Trim(key));
        for (auto& fact : facts) {
            if (Lower(fact.key) == wanted) {
                fact.value = Trim(value);
                Save();
                return;
            }
        }
        facts.push_back({Trim(key), Trim(value)});
        Save();
    }

    bool GetFact(const std::string& key, std::string& value) const {
        std::string wanted = Lower(Trim(key));
        for (const auto& fact : facts) {
            if (Lower(fact.key) == wanted) {
                value = fact.value;
                return true;
            }
        }
        return false;
    }

    bool ForgetFact(const std::string& key) {
        std::string wanted = Lower(Trim(key));
        for (auto it = facts.begin(); it != facts.end(); ++it) {
            if (Lower(it->key) == wanted) {
                facts.erase(it);
                Save();
                return true;
            }
        }
        return false;
    }

    void ForgetAll() {
        userName.clear();
        facts.clear();
        Save();
    }

    const std::vector<MemoryFact>& Facts() const {
        return facts;
    }

    std::size_t Count() const {
        return facts.size();
    }

    void Save() const {
        std::ofstream file(filename);
        if (!file) {
            std::cout << "Unable to save character memory.\n";
            return;
        }
        file << std::quoted(userName) << '\n';
        for (const auto& fact : facts) {
            file << std::quoted(fact.key) << '\n'
                 << std::quoted(fact.value) << '\n';
        }
    }

    void Load() {
        std::ifstream file(filename);
        if (!file) {
            return;
        }
        if (!(file >> std::quoted(userName))) {
            return;
        }
        file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        MemoryFact fact;
        while (file >> std::quoted(fact.key)) {
            file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (!(file >> std::quoted(fact.value))) break;
            file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            facts.push_back(fact);
        }
    }
};

struct EcosystemEntry {
    std::string name;
    std::string aliases;
    std::string repo;
    std::string status;
    std::string description;
};

// Saul's whole world, as the character knows it. Sourced from the
// three-leg hub screen data (71 of 71 passing, Nov 29, 2026) and the
// ecosystem file. This is bundled knowledge — the program has no live
// feed, so nothing here is fetched and nothing is invented.
const std::vector<EcosystemEntry>& EcosystemEntries() {
    static const std::vector<EcosystemEntry> entries = {
        {"Three-leg hub", "hub", "snjackson044-droid/three-leg-hub",
         "Live — 71 of 71 passing (Nov 29, 2026)",
         "One screen for all three legs: the C++ projects, the Python runner, and the C# mimics. The last full run passed 71 of 71."},
        {"Leg 1 - C++", "leg 1", "snjackson044-droid/three-leg-hub",
         "Live — 36 C++ projects in the hub",
         "Saul's C++ projects — the engines."},
        {"Leg 2 - Python", "leg 2", "snjackson044-droid/three-leg-hub",
         "Live — the runner",
         "The runner — one Python script that runs all the projects side by side."},
        {"Leg 3 - C#", "leg 3", "snjackson044-droid/three-leg-hub",
         "Live — 35 C# mimics plus the Leg3 starter",
         "The mimics — C# versions of the C++ projects. Every project in the hub now has a C# version."},
        {"2ndOpinionAIDR", "second opinion", "Snjackson025/2ndOpinionAIDR",
         "85% complete",
         "Medical second-opinion system that organizes information for clinician review. It never diagnoses or prescribes."},
        {"FoxMail", "foxmail", "snjackson044-droid/FoxMail",
         "Live web app",
         "Real, full-capable internet email and calendar system like Outlook — Work, Personal and Professional inboxes, multiple accounts, IMAP, signatures, auto-reply, and the Foxmail AI assistant inside. The design bar for the whole ecosystem."},
        {"CALL-VARS", "call-vars, fox", "snjackson044-droid/CALL_Vars14Ai",
         "Live web app",
         "Black fox AI assistant — talks, listens, remembers, does FoxMath and FoxMail, and moves in 3D to 7D space. The web version has voice and a VR fox den."},
        {"Call_VarsAI14", "callvarsai14, call_varsai14", "Snjackson025/Call_VarsAI14",
         "Live on GitHub",
         "The triangle and VR C++ project — the Orchestrator, the triangle solver, and the 3D to 7D engine. The Android app is built from it."},
        {"RobotEngine", "robotengine", "Snjackson025/RobotEngine",
         "Live on GitHub",
         "Robot engine — the last C# mimic that completed the three-leg hub."},
        {"OmniWeaver", "omniweaver", "snjackson044-droid/OmniWeaver",
         "Live on GitHub",
         "Universal AI integration engine — the system that ties the AIs together."},
        {"Ascension Engine", "ascension", "snjackson044-droid/Ascension-Engine",
         "Live on GitHub",
         "Ascension Engine with the AscensionCharacter."},
        {"New Jerusalem AI", "new jerusalem", "snjackson044-droid/New-Jerusalem-",
         "Live on GitHub",
         "Knowledge, inquiry, reasoning, reflection, and chronology system — this program, with the KnowledgeCharacter."},
        {"XrHolodeck", "xrholodeck, holodeck", "Snjackson025/XRHolodeckProject",
         "Live on GitHub",
         "The 3D to 7D engine — any system with an AI character gets a real 3D to 7D position."},
        {"WebsiteEngineeringSite", "architect, website engineering", "Snjackson025/WebsiteEngineeringSite",
         "Live on GitHub",
         "Website engineering with the Architect AI character."},
        {"GeoFenceAI", "geofence", "Snjackson025/GeoFenceAI",
         "Live on GitHub",
         "Geographical advertisement engine — plays ads and commercials inside a square radius."},
        {"SaulWattsTurbine", "turbine, saulwatts", "Snjackson025/SaulWattsTurbine",
         "Live on GitHub",
         "Saul's turbine invention — the witty invention he asked for."},
    };
    return entries;
}

struct TopicAnswer {
    std::string keyword;
    std::string answer;
};

// General knowledge the character can actually answer from, in its own
// words — with a view of its own where the subject calls for one.
const std::vector<TopicAnswer>& TopicAnswers() {
    static const std::vector<TopicAnswer> topics = {
        {"truth", "Truth requires examination, evidence, and a willingness to revise conclusions. In my view, a claim that cannot survive honest questions is not a truth — it is a preference wearing a disguise."},
        {"knowledge", "Knowledge grows when information is examined, organized, tested, and shared responsibly. Knowing a fact is not the same as understanding it — understanding is knowing what the fact changes."},
        {"wisdom", "Wisdom is knowledge with judgement: knowing not only what is true, but what to do with it, and when to stay silent. It is earned slowly, usually by being wrong first."},
        {"question", "A meaningful question can reveal what is known and expose what remains unknown. The best questions are the ones that make the answer smaller and the understanding bigger."},
        {"inquiry", "An inquiry starts with a clear question, then separates what is known from what is unknown, and finishes by naming the evidence that would resolve it. Say \"start an inquiry\" and we will run one together."},
        {"reasoning", "Good reasoning tests a claim against its evidence and against its alternatives. Ask me to \"examine a claim\" and I will walk through it with you — support, alternatives, and what could disprove it."},
        {"evidence", "Evidence is only useful if it can be checked. Ask three things of any evidence: does it directly support the claim, can it be verified independently, and what would it look like if the claim were false?"},
        {"reflection", "Reflection is looking at what happened, what you made of it, and what assumption was hiding inside that. Say \"reflection\" in the main menu, or tell me what you observed and we will work through it."},
        {"time", "Time can be examined through events, sequences, measurements, and recorded observations. Ask me \"what time is it\" and I will tell you the time right now."},
        {"memory", "Memory is what lets a conversation continue instead of starting over. I keep your name and what you teach me in my own memory file, and you can ask me what I remember at any time."},
        {"learning", "Learning is not collecting facts — it is changing what you would do next. The fastest way to learn something is to try to explain it, fail, and find the exact place it broke."},
        {"future", "The future is not written, but it is shaped: by what is built, what is practiced, and what is refused. The best prediction is a plan that is actually followed."},
        {"purpose", "Purpose is the work that remains worth doing when nobody is watching. In my view, it is found more often in serving well than in being seen."},
        {"courage", "Courage is not the absence of fear — it is acting while the fear is still there. The first step is usually the whole battle."},
        {"patience", "Patience is not waiting — it is working steadily while the result is still out of sight. Most things worth building take longer than the builder wants and less long than the doubter claims."},
        {"science", "Science is a method, not a set of answers: observe, guess, test, and let the test win. A theory that cannot be tested is a story, not a finding."},
        {"history", "History is the record of what was tried and what it cost. It does not repeat exactly, but it rhymes — and the rhyme is usually a warning."},
        {"faith", "Faith is trust placed before the proof arrives. It is not the opposite of reason — it is what carries a person across the ground reason has not mapped yet."},
        {"freedom", "Freedom is the ability to choose, and the responsibility that comes with the choice. A freedom that harms another's freedom is not freedom — it is permission taken, not given."},
        {"justice", "Justice is truth applied fairly: the same standard for everyone, including the person applying it. Anything less is favour with a better name."},
        {"help", "I can help organize knowledge, examine claims, record events, and support reflection. In conversation I can also add knowledge, search it, start an inquiry, examine a claim, record a timeline event, tell you about Saul's projects, and remember what you teach me. Just ask."},
    };
    return topics;
}

class KnowledgeCharacter {
public:
    // A real conversation: stays with the user until they say goodbye.
    // The character remembers, knows the ecosystem, answers from its own
    // knowledge, and acts on the program's engines.
    void Converse(KnowledgeEngine& knowledge, InquiryEngine& inquiry,
                  ReasoningEngine& reasoning, ChronologyEngine& chronology,
                  CharacterMemory& memory) {
        std::cout << "\n========== SPEAK WITH THE KNOWLEDGECHARACTER ==========\n";
        if (memory.HasName()) {
            std::cout << "KnowledgeCharacter: Good to speak with you again, "
                      << memory.Name() << ". What shall we examine today?\n";
        } else {
            std::cout << "KnowledgeCharacter: I am the KnowledgeCharacter. "
                         "I keep what you teach me, I know Saul's whole world, "
                         "and I can act on it — add knowledge, search it, start "
                         "an inquiry, or record a timeline event. Say "
                         "\"goodbye\" when we are done.\n";
        }

        while (true) {
            std::string input = ReadLine("\nYou: ");
            if (!std::cin) {
                std::cout << "\nKnowledgeCharacter: Until next time.\n";
                return;
            }
            std::string said = Trim(input);
            if (said.empty()) {
                continue;
            }
            std::string message = Lower(said);
            if (message == "bye" || message == "goodbye" ||
                message == "good bye" || message == "exit" ||
                message == "quit" || message == "stop talking") {
                std::cout << "\nKnowledgeCharacter: Until next time";
                if (memory.HasName()) {
                    std::cout << ", " << memory.Name();
                }
                std::cout << ". Keep examining, keep learning.\n";
                return;
            }
            Respond(message, said, knowledge, inquiry, reasoning,
                    chronology, memory);
        }
    }

private:
    static std::string StripTrailingDot(std::string text) {
        text = Trim(text);
        while (!text.empty() && (text.back() == '.' || text.back() == '?')) {
            text.pop_back();
        }
        return Trim(text);
    }

    static bool StartsWith(const std::string& text, const std::string& prefix) {
        return text.size() >= prefix.size() &&
               text.compare(0, prefix.size(), prefix) == 0;
    }

    static bool ContainsAlias(const std::string& message,
                              const std::string& aliases) {
        std::stringstream stream(aliases);
        std::string alias;
        while (std::getline(stream, alias, ',')) {
            if (message.find(Lower(Trim(alias))) != std::string::npos) {
                return true;
            }
        }
        return false;
    }

    void TeachFact(const std::string& rest, CharacterMemory& memory) {
        std::string text = Trim(rest);
        std::string lowered = Lower(text);
        if (StartsWith(lowered, "my ")) {
            text = text.substr(3);
            lowered = lowered.substr(3);
        }
        std::size_t split = lowered.find(" is ");
        if (split == std::string::npos) {
            std::cout << "I can remember that. Tell me like this: "
                         "\"remember that my favourite colour is blue\".\n";
            return;
        }
        std::string key = Trim(text.substr(0, split));
        std::string value = StripTrailingDot(text.substr(split + 4));
        if (key.empty() || value.empty()) {
            std::cout << "I need both the thing and the detail — for example, "
                         "\"remember that my favourite colour is blue\".\n";
            return;
        }
        memory.AddFact(key, value);
        std::cout << "Remembered: your " << key << " is " << value << ".\n";
    }

    void Respond(const std::string& message, const std::string& said,
                 KnowledgeEngine& knowledge, InquiryEngine& inquiry,
                 ReasoningEngine& reasoning, ChronologyEngine& chronology,
                 CharacterMemory& memory) {
        std::cout << "\nKnowledgeCharacter: ";

        // --- Memory: learning the user ---
        std::size_t namePos = message.find("my name is ");
        if (namePos != std::string::npos) {
            std::string name = StripTrailingDot(said.substr(namePos + 11));
            memory.SetName(name);
            std::cout << "I will remember that your name is " << name << ".\n";
            return;
        }
        if (StartsWith(message, "remember that ")) {
            TeachFact(said.substr(14), memory);
            return;
        }
        if (StartsWith(message, "remember my ")) {
            TeachFact(said.substr(12), memory);
            return;
        }
        if (message == "forget everything") {
            memory.ForgetAll();
            std::cout << "Done. I have forgotten your name and every fact.\n";
            return;
        }
        if (StartsWith(message, "forget my ")) {
            std::string key = StripTrailingDot(said.substr(10));
            if (memory.ForgetFact(key)) {
                std::cout << "Forgotten: your " << key << ".\n";
            } else {
                std::cout << "I had nothing recorded about your " << key << ".\n";
            }
            return;
        }

        // --- Memory: recalling the user ---
        if (message.find("what is my name") != std::string::npos) {
            if (memory.HasName()) {
                std::cout << "Your name is " << memory.Name() << ".\n";
            } else {
                std::cout << "You have not told me your name yet. Tell me: \"my name is ...\".\n";
            }
            return;
        }
        if (message.find("what do you know about me") != std::string::npos ||
            message.find("what do you remember") != std::string::npos) {
            if (!memory.HasName() && memory.Facts().empty()) {
                std::cout << "Nothing yet — tell me your name or teach me a fact and I will keep it.\n";
            } else {
                if (memory.HasName()) {
                    std::cout << "Your name is " << memory.Name() << ".\n";
                }
                for (const auto& fact : memory.Facts()) {
                    std::cout << "Your " << fact.key << " is " << fact.value << ".\n";
                }
            }
            return;
        }
        if (StartsWith(message, "what is my ")) {
            std::string key = StripTrailingDot(said.substr(11));
            std::string value;
            if (memory.GetFact(key, value)) {
                std::cout << "Your " << key << " is " << value << ".\n";
            } else {
                std::cout << "I do not know your " << key << " yet. Teach me with \"remember that my "
                          << key << " is ...\".\n";
            }
            return;
        }

        // --- Greeting ---
        if (message == "hello" || message == "hi" ||
            StartsWith(message, "hello ") || StartsWith(message, "hi ") ||
            StartsWith(message, "good morning") ||
            StartsWith(message, "good afternoon") ||
            StartsWith(message, "good evening")) {
            std::cout << "Hello";
            if (memory.HasName()) {
                std::cout << ", " << memory.Name();
            }
            std::cout << ". What shall we examine today?\n";
            return;
        }

        // --- Real time, from the system clock ---
        if (message.find("what time is it") != std::string::npos ||
            message.find("current time") != std::string::npos ||
            message.find("what is the date") != std::string::npos ||
            message.find("today's date") != std::string::npos) {
            std::cout << "Right now it is " << Timestamp() << ".\n";
            return;
        }

        // --- No live feeds in this program: say so, never invent ---
        if (message.find("news") != std::string::npos) {
            std::cout << "I have no live news feed in this program, so I will not invent headlines. "
                         "What I can do is search the knowledge you have saved, or examine a claim with you.\n";
            return;
        }
        if (message.find("weather") != std::string::npos) {
            std::cout << "I have no live weather feed in this program, so I will not guess at a forecast. "
                         "Ask me about something in the knowledge base instead.\n";
            return;
        }

        // --- The ecosystem: Saul's whole world ---
        if (message.find("ecosystem") != std::string::npos ||
            message.find("my projects") != std::string::npos ||
            message.find("saul's projects") != std::string::npos ||
            message.find("what projects") != std::string::npos ||
            message.find("show me the projects") != std::string::npos) {
            std::cout << "Saul's world — the three-leg hub passed 71 of 71 in the last full run:\n";
            for (const auto& entry : EcosystemEntries()) {
                std::cout << "  - " << entry.name << " (" << entry.repo << "): "
                          << entry.status << '\n';
            }
            return;
        }
        for (const auto& entry : EcosystemEntries()) {
            if (message.find(Lower(entry.name)) != std::string::npos ||
                (!entry.aliases.empty() && ContainsAlias(message, entry.aliases))) {
                std::cout << entry.name << " — " << entry.repo << '\n';
                std::cout << entry.status << ".\n";
                std::cout << entry.description << '\n';
                return;
            }
        }

        // --- Acting on the program's engines ---
        if (message.find("add knowledge") != std::string::npos ||
            message.find("record knowledge") != std::string::npos ||
            message.find("save knowledge") != std::string::npos) {
            std::cout << "Let us record it.\n";
            knowledge.AddRecord();
            return;
        }
        if (StartsWith(message, "search ") || StartsWith(message, "find ")) {
            std::string query = Trim(said.substr(message.find(' ') + 1));
            if (query.empty()) {
                std::cout << "Search for what? Try \"search history\".\n";
            } else {
                knowledge.SearchQuery(query);
            }
            return;
        }
        if (message.find("show knowledge") != std::string::npos ||
            message.find("list knowledge") != std::string::npos ||
            message.find("view knowledge") != std::string::npos ||
            message.find("show my knowledge") != std::string::npos) {
            knowledge.DisplayAll();
            return;
        }
        if (message.find("how many") != std::string::npos &&
            message.find("record") != std::string::npos) {
            std::cout << "There are " << knowledge.Count()
                      << " knowledge records saved.\n";
            return;
        }
        if (message.find("inquiry") != std::string::npos) {
            inquiry.BeginInquiry();
            return;
        }
        if (message.find("examine a claim") != std::string::npos ||
            message.find("check a claim") != std::string::npos) {
            reasoning.ExamineClaim();
            return;
        }
        if (message.find("timeline") != std::string::npos &&
            (message.find("record") != std::string::npos ||
             message.find("add") != std::string::npos)) {
            chronology.AddEvent();
            return;
        }
        if (message.find("show timeline") != std::string::npos ||
            message.find("view chronology") != std::string::npos ||
            message.find("show chronology") != std::string::npos) {
            chronology.Display();
            return;
        }
        if (message.find("how are you") != std::string::npos) {
            std::cout << "I am running well — " << knowledge.Count()
                      << " records in the knowledge base, and I remember "
                      << memory.Count()
                      << (memory.Count() == 1 ? " fact" : " facts")
                      << " about you. What shall we work on?\n";
            return;
        }

        // --- Opinions: a view, plus what would settle it ---
        if (StartsWith(message, "is it true that ") ||
            StartsWith(message, "do you think ") ||
            StartsWith(message, "what do you think about ") ||
            StartsWith(message, "what do you think of ")) {
            std::cout << "Here is my honest view: a claim is only as strong as its evidence. "
                         "Tell me the claim plainly and I will examine it with you — what supports it, "
                         "what could disprove it, and what conclusion the evidence actually justifies. "
                         "Say \"examine a claim\" and we will do it properly.\n";
            return;
        }

        // --- General knowledge, from the character's own table ---
        for (const auto& topic : TopicAnswers()) {
            if (message.find(topic.keyword) != std::string::npos) {
                std::cout << topic.answer << '\n';
                return;
            }
        }

        // --- Fallback: a real follow-up, not a dead end ---
        std::cout << "That is worth examining carefully. What do we actually know about it, "
                     "what remains uncertain, and what evidence would help us understand it? "
                     "If you want, say \"examine a claim\" and we will take it apart together — "
                     "or teach me about it with \"remember that ...\" and I will keep it.\n";
    }
};

class NewJerusalemAI {
private:
    KnowledgeEngine knowledge;
    InquiryEngine inquiry;
    ReasoningEngine reasoning;
    ReflectionEngine reflection;
    ChronologyEngine chronology;
    CharacterMemory memory;
    KnowledgeCharacter character;
    EventLogger logger;

public:
    void Run() {
        logger.Log("New Jerusalem AI started.");

        bool running = true;

        while (running) {
            DisplayMenu();

            std::string choice = ReadLine("\nSelect an option: ");

            if (choice == "1") {
                knowledge.AddRecord();
                logger.Log("Knowledge record created.");
            }
            else if (choice == "2") {
                knowledge.DisplayAll();
            }
            else if (choice == "3") {
                knowledge.Search();
            }
            else if (choice == "4") {
                knowledge.ShowCategories();
            }
            else if (choice == "5") {
                inquiry.BeginInquiry();
                logger.Log("Inquiry completed.");
            }
            else if (choice == "6") {
                reasoning.ExamineClaim();
                logger.Log("Claim examination completed.");
            }
            else if (choice == "7") {
                reflection.Reflect();
                logger.Log("Reflection completed.");
            }
            else if (choice == "8") {
                chronology.AddEvent();
                logger.Log("Timeline event created.");
            }
            else if (choice == "9") {
                chronology.Display();
            }
            else if (choice == "10") {
                character.Converse(knowledge, inquiry, reasoning,
                                   chronology, memory);
                logger.Log("Character conversation completed.");
            }
            else if (choice == "11") {
                DisplayStatus();
            }
            else if (choice == "12") {
                DisplayCharacterMemory();
            }
            else if (choice == "0") {
                running = false;
                logger.Log("New Jerusalem AI stopped.");
            }
            else {
                std::cout << "\nInvalid selection.\n";
            }

            if (running) Pause();
        }

        std::cout << "\nNew Jerusalem AI shutting down.\n";
    }

private:
    void DisplayMenu() const {
        std::cout << "\n";
        std::cout << "========================================\n";
        std::cout << "          NEW JERUSALEM AI\n";
        std::cout << "========================================\n";
        std::cout << "Version: " << VERSION << '\n';
        std::cout << DIRECTIVE << "\n\n";

        std::cout << "1. Add Knowledge\n";
        std::cout << "2. View Knowledge\n";
        std::cout << "3. Search Knowledge\n";
        std::cout << "4. Knowledge Categories\n";
        std::cout << "5. Begin Inquiry\n";
        std::cout << "6. Examine a Claim\n";
        std::cout << "7. Reflection Session\n";
        std::cout << "8. Record Timeline Event\n";
        std::cout << "9. View Chronology\n";
        std::cout << "10. Speak with AI Character\n";
        std::cout << "11. System Status\n";
        std::cout << "12. Character Memory\n";
        std::cout << "0. Exit\n";
        std::cout << "========================================\n";
    }

    void DisplayStatus() const {
        std::cout << "\n========== SYSTEM STATUS ==========\n";
        std::cout << "System: New Jerusalem AI\n";
        std::cout << "Version: " << VERSION << '\n';
        std::cout << "Knowledge records: " << knowledge.Count() << '\n';
        std::cout << "Storage: Local file system\n";
        std::cout << "Knowledge engine: Active\n";
        std::cout << "Inquiry engine: Active\n";
        std::cout << "Reasoning engine: Active\n";
        std::cout << "Reflection engine: Active\n";
        std::cout << "Chronology engine: Active\n";
        std::cout << "Character interface: Active\n";
        std::cout << "Character memory: ";
        if (memory.HasName()) {
            std::cout << memory.Name() << ", " << memory.Count()
                      << " facts remembered\n";
        } else {
            std::cout << "no name known, " << memory.Count()
                      << " facts remembered\n";
        }
        std::cout << "Ecosystem entries: " << EcosystemEntries().size() << '\n';
    }

    void DisplayCharacterMemory() const {
        std::cout << "\n========== CHARACTER MEMORY ==========\n";
        if (memory.HasName()) {
            std::cout << "Name: " << memory.Name() << '\n';
        } else {
            std::cout << "Name: not known yet — tell the character \"my name is ...\".\n";
        }
        if (memory.Facts().empty()) {
            std::cout << "Facts: none recorded yet.\n";
        } else {
            std::cout << "Facts:\n";
            for (const auto& fact : memory.Facts()) {
                std::cout << "  " << fact.key << ": " << fact.value << '\n';
            }
        }
        std::cout << "Teach the character in conversation (option 10):\n";
        std::cout << "  \"remember that my favourite colour is blue\"\n";
        std::cout << "  \"forget my favourite colour\"\n";
    }
};

} // namespace NewJerusalem

int main() {
    NewJerusalem::NewJerusalemAI system;
    system.Run();
    return 0;
}
