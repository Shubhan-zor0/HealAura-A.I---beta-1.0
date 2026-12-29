#include <algorithm>
#include <cctype>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

using namespace std;

// HealAura Dubai Edition - offline health-information assistant.
// Compatible with C++11 and newer compilers.
// No APIs, external libraries, diagnosis or prescriptions.

struct Topic {
    string name, category, keywords, overview, care, seek;
};

string lowerText(string text) {
    transform(text.begin(), text.end(), text.begin(),
        [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    return text;
}

vector<string> tokenize(const string& text) {
    vector<string> result;
    string current;

    for (unsigned char ch : lowerText(text)) {
        if (isalnum(ch)) {
            current += static_cast<char>(ch);
        } else if (!current.empty()) {
            result.push_back(current);
            current.clear();
        }
    }
    if (!current.empty()) result.push_back(current);
    return result;
}

bool containsPhrase(const string& text, const vector<string>& phrases) {
    for (const string& phrase : phrases)
        if (text.find(phrase) != string::npos) return true;
    return false;
}

bool containsWord(const vector<string>& words, const string& target) {
    return find(words.begin(), words.end(), target) != words.end();
}

bool isCommonQuestionWord(const string& word) {
    static const set<string> fillerWords = {
        "about", "and", "are", "can", "could", "do", "does", "for",
        "give", "help", "i", "is", "it", "me", "my", "of", "please",
        "tell", "the", "to", "what", "when", "where", "which", "who",
        "why", "with", "you"
    };
    return fillerWords.count(word) != 0;
}

bool isEducationalQuestion(const string& text) {
    return containsPhrase(text, {
        "what is ", "what are ", "explain ", "define ",
        "tell me about ", "information about ", "meaning of "
    });
}

bool isNegatedPhrase(const string& text, const string& phrase) {
    const vector<string> negations = {
        "no ", "not ", "not having ", "do not have ", "don't have ",
        "does not have ", "doesn't have ", "without ", "denies ", "no signs of "
    };
    for (const string& negation : negations)
        if (text.find(negation + phrase) != string::npos) return true;
    return false;
}

string removeDeniedSymptoms(string text) {
    const vector<string> symptoms = {
        "chest pain", "shortness of breath", "trouble breathing",
        "difficulty breathing", "back pain", "headache", "fever",
        "dizziness", "wheezing", "stomach ache", "sore throat",
        "asthma", "migraine", "allergy", "dehydration", "cough",
        "vomiting", "diarrhoea", "diarrhea", "rash"
    };

    for (const string& symptom : symptoms) {
        if (isNegatedPhrase(text, symptom)) {
            size_t position = text.find(symptom);
            while (position != string::npos) {
                text.replace(position, symptom.size(), symptom.size(), ' ');
                position = text.find(symptom, position + symptom.size());
            }
        }
    }
    return text;
}

bool emergencyNow(const string& text) {
    const vector<string> currentContext = {
        "i have", "i'm having", "im having", "my dad", "my mum", "my mom",
        "my father", "my mother", "my friend", "my brother", "my sister",
        "someone has", "someone is", "is having", "right now", "happening now",
        "started just now", "my child", "my son", "my daughter"
    };

    if (isEducationalQuestion(text) && !containsPhrase(text, currentContext))
        return false;

    const vector<string> criticalSigns = {
        "cant breathe", "can't breathe", "cannot breathe", "not breathing",
        "difficulty breathing", "trouble breathing", "shortness of breath",
        "severe breathing difficulty", "unconscious", "not waking", "not responding",
        "collapsed and not responding", "severe bleeding", "bleeding heavily",
        "face drooping", "slurred speech", "one sided weakness", "one-sided weakness",
        "throat swelling", "tongue swelling", "blue lips", "grey lips", "gray lips",
        "medical emergency", "urgent medical help"
    };

    for (const string& sign : criticalSigns)
        if (text.find(sign) != string::npos && !isNegatedPhrase(text, sign))
            return true;

    if (text.find("poisoning") != string::npos &&
        text.find("food poisoning") == string::npos) return true;

    const vector<string> otherEmergencySigns = {
        "chest pain", "heart attack", "stroke symptoms", "i think im having a stroke",
        "i think i'm having a stroke", "heat exhaustion and confused", "heat stroke",
        "heatstroke", "anaphylaxis", "seizure", "overdose", "poisoned",
        "swallowed poison", "ingested poison", "chemical poisoning", "poison exposure",
        "severe allergic reaction"
    };

    for (const string& sign : otherEmergencySigns)
        if (text.find(sign) != string::npos && !isNegatedPhrase(text, sign))
            return true;

    return false;
}

bool wellbeingConcern(const string& text) {
    return containsPhrase(text, {
        "suicid", "kill myself", "hurt myself", "self harm", "self-harm",
        "end my life", "i might harm myself"
    });
}

int scoreTopic(const Topic& topic, const vector<string>& queryWords,
               const string& fullQuery) {
    const string name = lowerText(topic.name);
    const string category = lowerText(topic.category);
    const string keywordText = lowerText(topic.keywords);
    const vector<string> nameWords = tokenize(name);
    const vector<string> keywordWords = tokenize(keywordText);
    const vector<string> categoryWords = tokenize(category);

    int score = 0;
    set<string> counted;

    if (!name.empty() && fullQuery.find(name) != string::npos) score += 8;

    for (const string& word : queryWords) {
        if (word.size() < 3 || word == "pain" || isCommonQuestionWord(word) || counted.count(word)) continue;
        counted.insert(word);

        if (!nameWords.empty() && word == nameWords[0]) score += 7;
        else if (containsWord(nameWords, word)) score += 5;
        else if (containsWord(keywordWords, word)) score += 3;
        else if (containsWord(categoryWords, word)) score += 1;
    }
    return score;
}

int findBestTopic(const vector<Topic>& database, const string& query) {
    const vector<string> queryWords = tokenize(query);
    int bestScore = 0, bestIndex = -1;

    for (size_t i = 0; i < database.size(); ++i) {
        int currentScore = scoreTopic(database[i], queryWords, query);
        if (currentScore > bestScore) {
            bestScore = currentScore;
            bestIndex = static_cast<int>(i);
        }
    }
    return bestScore >= 3 ? bestIndex : -1;
}

void showTopic(const Topic& topic) {
    cout << "\nHealAura | " << topic.name << " [" << topic.category << "]\n";
    cout << "Overview: " << topic.overview << "\n";
    cout << "General information: " << topic.care << "\n";
    cout << "When to seek help: " << topic.seek << "\n";
        cout << "\nI hope this gives you a useful starting point. This is general information only, not a diagnosis or treatment plan.\n";
    cout << "For personal symptoms or concerns, contact a qualified healthcare professional.\n\n";
}

void showDubaiContacts() {
    cout << "\nDUBAI / UAE HEALTH AND EMERGENCY CONTACTS\n";
    cout << "-----------------------------------------\n";
    cout << "Ambulance (medical emergency): 998\n";
    cout << "Police: 999\n";
    cout << "Civil Defence / Fire: 997\n";
    cout << "Dubai Health Authority (DHA): 800 342 (800 DHA)\n";
    cout << "DHA call centre: listed as 24/7 by DHA.\n";
    cout << "\nDHA is a routine information/contact channel, not an emergency service.\n";
    cout << "For an immediate medical emergency, call 998.\n";
    cout << "If you are under 18, tell a parent, guardian or trusted adult.\n\n";
}

bool answerGeneralQuestion(const string& question) {
    vector<string> words = tokenize(question);
    string query;
    for (const string& word : words) {
        if (!query.empty()) query += ' ';
        query += word;
    }

    const vector<string> prefixes = {
        "what is ", "what are ", "what does ", "who is ", "who was ",
        "who invented ", "where is ", "where was ", "when was ",
        "when did ", "why is ", "how does ", "how do ", "how many ",
        "tell me about ", "explain ", "define "
    };
    for (const string& prefix : prefixes) {
        if (query.compare(0, prefix.size(), prefix) == 0) {
            query.erase(0, prefix.size());
            break;
        }
    }
    while (query.compare(0, 2, "a ") == 0 || query.compare(0, 3, "an ") == 0 ||
           query.compare(0, 4, "the ") == 0) {
        size_t space = query.find(' ');
        query.erase(0, space + 1);
    }

    static const map<string, string> answers = {
        {"photosynthesis", "Photosynthesis is how plants, algae and some bacteria use light to make sugars from water and carbon dioxide, usually releasing oxygen."},
        {"gravity", "Gravity is the attraction between objects with mass. Earth's gravity pulls objects toward the planet and gives them weight."},
        {"water", "Water is made of molecules containing two hydrogen atoms and one oxygen atom. Its chemical formula is H2O."},
        {"chemical formula of water", "Water's chemical formula is H2O: each molecule contains two hydrogen atoms and one oxygen atom."},
        {"largest planet", "Jupiter is the largest planet in our Solar System."},
        {"smallest planet", "Mercury is the smallest planet in our Solar System."},
        {"red planet", "Mars is called the Red Planet because iron-rich minerals in its surface dust give it a reddish appearance."},
        {"closest star to earth", "The Sun is the closest star to Earth."},
        {"largest ocean", "The Pacific Ocean is the largest ocean on Earth."},
        {"tallest mountain", "Mount Everest is the highest mountain above sea level."},
        {"boiling point of water", "At standard atmospheric pressure, pure water boils at 100°C (212°F). The boiling point changes with pressure and altitude."},
        {"freezing point of water", "Pure water freezes at 0°C (32°F) at standard atmospheric pressure."},
        {"capital of uae", "Abu Dhabi is the capital of the United Arab Emirates. Dubai is a major city, but it is not the capital."},
        {"capital of france", "Paris is the capital of France."},
        {"capital of japan", "Tokyo is the capital of Japan."},
        {"capital of india", "New Delhi is the capital of India."},
        {"capital of the united states", "Washington, D.C. is the capital of the United States."},
        {"capital of uk", "London is the capital of the United Kingdom."},
        {"capital of canada", "Ottawa is the capital of Canada."},
        {"capital of australia", "Canberra is the capital of Australia."},
        {"planets in the solar system", "There are eight recognized planets in our Solar System: Mercury, Venus, Earth, Mars, Jupiter, Saturn, Uranus and Neptune."},
        {"continents", "A commonly taught model has seven continents: Africa, Antarctica, Asia, Europe, North America, South America and Australia."},
        {"united nations", "The United Nations is an international organization founded in 1945 to provide a forum for cooperation on peace, security and other global issues."},
        {"python", "Python is a general-purpose programming language known for readable syntax. It is used for automation, data analysis, web development and education."},
        {"sun", "The Sun is the star at the centre of our Solar System. Its light and heat make life on Earth possible."},
        {"moon", "The Moon is Earth's natural satellite. It orbits Earth and reflects sunlight."},
        {"earth", "Earth is the third planet from the Sun and, as far as we know, the only world with life."},
        {"largest country", "Russia is the world's largest country by total area."},
        {"smallest country", "Vatican City is the world's smallest independent state by area."},
        {"largest desert", "Antarctica is the largest desert because deserts are defined by very low precipitation. The Sahara is the largest hot desert."},
        {"sahara", "The Sahara is the world's largest hot desert and spans much of North Africa."},
        {"who invented the telephone", "Alexander Graham Bell is commonly credited with patenting and developing an early practical telephone in the 1870s, building on work by several inventors."},
        {"when was the united nations founded", "The United Nations officially began on 24 October 1945, when its founding charter came into force."},
        {"when did world war 2 end", "World War II ended in 1945. The war in Europe ended in May; Japan announced its surrender in August, and the formal surrender was signed in September."},
        {"how many bones are in the adult human body", "A typical adult human skeleton has 206 bones, though natural variation and counting methods can affect the total."},
        {"how many sides does a hexagon have", "A hexagon has six sides."},
        {"how many days are in a leap year", "A leap year has 366 days, with an extra day added to February."},
        {"ocean", "An ocean is a vast body of salt water. The commonly recognized oceans are the Pacific, Atlantic, Indian, Southern and Arctic."},
        {"democracy", "Democracy is a form of government in which people have a role in choosing leaders or making decisions, commonly through elections."},
        {"climate change", "Climate change refers to long-term shifts in temperatures and weather patterns. Recent global warming is primarily driven by human greenhouse-gas emissions."},
        {"black hole", "A black hole is a region of space where gravity is so strong that nothing, including light, can escape from within its event horizon."},
        {"atom", "An atom is the basic unit of a chemical element. It has a nucleus of protons and usually neutrons, surrounded by electrons."},
        {"mammal", "A mammal is a vertebrate animal whose females produce milk for their young. Mammals have hair or fur at some stage of life."},
        {"speed of light", "In a vacuum, light travels at about 299,792 kilometres per second (about 186,282 miles per second)."},
        {"pi", "Pi (π) is the ratio of a circle's circumference to its diameter. It is approximately 3.14159."},
        {"weather", "I can't check live weather while offline. Please check a local forecast for current conditions."},
        {"will it rain", "I can't check live weather while offline. Please check a local forecast for current conditions."}
    };

    map<string, string>::const_iterator answer = answers.find(query);
    if (answer == answers.end()) return false;
    cout << answer->second << "\\n";
    return true;
}

void showHelp() {

    cout << "\nHOW TO USE HEALAURA\n";
    cout << "-------------------\n";
    cout << "Ask a general question, for example:\n";
    cout << "  What is migraine?\n";
    cout << "  Tell me about dehydration\n";
    cout << "  Dust allergy\n";
    cout << "  Heat exhaustion\n";
    cout << "  Healthy hydration\n";
    cout << "\nCommands: topics | dubai | emergency | help | history | clear | bye\n";
    cout << "Use short, clear keywords for better topic matching.\n\n";
}

void showTopics(const vector<Topic>& database) {
    cout << "\nHEALTH INFORMATION LIBRARY (" << database.size() << " TOPICS)\n";
    cout << "-----------------------------------------------\n";
    for (size_t i = 0; i < database.size(); ++i)
        cout << i + 1 << ". " << database[i].name
             << " - " << database[i].category << "\n";
    cout << "\n";
}

void saveHistory(vector<string>& history, const string& message) {
    history.push_back(message);
    if (history.size() > 8) history.erase(history.begin());
}

vector<Topic> topics() {
    return {
        {"Common cold","Respiratory","cold runny nose sneezing blocked nose congestion",
         "A common viral infection that can cause a runny nose, congestion, sneezing and cough.",
         "Rest, drink fluids and consider saline nasal spray. Reduce close contact while unwell.",
         "Seek medical advice for breathing difficulty, chest pain, dehydration or symptoms that are severe or worsening."},

        {"Influenza (flu)","Respiratory","flu influenza fever chills body aches cough",
         "A viral respiratory illness that can cause fever, aches, tiredness and cough.",
         "Rest, drink fluids and avoid close contact with others while ill.",
         "Get prompt care for breathing difficulty, chest pain, confusion or dehydration. A clinician can assess whether antiviral treatment is appropriate."},

        {"Fever","General","fever temperature chills hot high temperature",
         "A raised body temperature is often a sign of infection or inflammation.",
         "Rest, drink fluids and avoid overheating. Monitor how you feel.",
         "Urgent assessment is needed for confusion, seizure, stiff neck, breathing difficulty or a very unwell child."},

        {"Sore throat","Respiratory","sore throat swallowing tonsils throat pain",
         "A sore throat can be caused by viruses, irritation, dryness or sometimes bacteria.",
         "Drink fluids, rest your voice and try warm drinks if comfortable.",
         "Seek urgent care for difficulty breathing or swallowing, drooling, or rapidly worsening symptoms."},

        {"Headache","Neurology","headache head pain tension",
         "Headaches have many possible causes, including tension, dehydration, infection and migraine.",
         "Rest somewhere quiet, drink water and note possible triggers.",
         "Get urgent help for a sudden extremely severe headache, weakness, confusion, fainting or stiff neck."},

        {"Migraine","Neurology","migraine one sided headache light sensitivity nausea aura",
         "Migraine can cause recurring head pain, nausea and sensitivity to light or sound.",
         "Rest in a quiet dim room and keep track of possible triggers.",
         "Seek urgent care for a new or unusual severe headache, weakness, speech difficulty or vision changes."},

        {"Dehydration","General","dehydration thirsty dark urine dry mouth weakness fluids",
         "Dehydration happens when the body loses more fluid than it takes in. Hot weather, humidity and outdoor activity in the UAE can increase fluid loss.",
         "Take small, regular sips of water. Oral rehydration solution may help replace fluid and salts.",
         "Urgent care is needed for confusion, fainting, inability to drink or very little urine."},

        {"Asthma","Respiratory","asthma wheezing inhaler breathless chest tightness",
         "Asthma can cause episodes of wheezing, coughing and breathing difficulty.",
         "Follow the person's prescribed asthma action plan and avoid known triggers.",
         "Call emergency services for severe breathing difficulty, blue/grey lips or if prescribed reliever treatment is not helping as directed."},

        {"Heat exhaustion","Climate","heat exhaustion hot dizzy sweating weakness summer",
         "Heat exhaustion can happen when the body overheats. Dubai's hot weather and humidity can increase risk, especially during outdoor activity.",
         "Move to a cool place, loosen extra clothing, cool the skin and sip water if fully alert.",
         "Confusion, collapse, seizure or very high body temperature may indicate heat stroke: call emergency services immediately and begin cooling."},

        {"Heat stroke","Emergency","heatstroke heat stroke confusion collapse very hot",
         "Heat stroke is a life-threatening overheating emergency.",
         "Call emergency services immediately. Move to a cooler place and cool the person with cool water or wet cloths while waiting.",
         "Emergency now. Do not delay for an online response."},

        {"Dust irritation and allergy","Allergy","dust sand allergy sneezing itchy eyes runny nose",
         "Desert dust, sand and indoor dust can irritate the nose, eyes and airways and may trigger allergies or asthma.",
         "Reduce dust exposure, keep windows closed during dusty conditions and rinse with clean water or saline as appropriate.",
         "Seek urgent help for wheezing, chest tightness or trouble breathing."},

        {"Food allergy","Allergy","food allergy hives swelling itching reaction",
         "Food allergies can cause symptoms ranging from itching or hives to a severe whole-body reaction.",
         "Avoid the suspected trigger until assessed and tell a trusted adult or clinician about the reaction.",
         "Tongue or throat swelling, breathing trouble, faintness or rapidly spreading symptoms can be anaphylaxis: use prescribed emergency medicine if available and call emergency services."},

        {"Anaphylaxis","Emergency","anaphylaxis severe allergy throat swelling tongue breathing",
         "Anaphylaxis is a severe, rapidly developing allergic emergency.",
         "Use the person's prescribed adrenaline auto-injector immediately if available; do not make them stand or walk.",
         "Call emergency services immediately even if symptoms improve."},

        {"Stomach ache","Digestive","stomach ache abdominal pain belly cramps",
         "Abdominal pain can have many causes, from indigestion to conditions needing urgent assessment.",
         "Rest, sip fluids and note where the pain is and when it began. Avoid guessing the cause.",
         "Urgent care for severe or worsening pain, a hard/swollen abdomen, fainting, blood in vomit or stool, or pregnancy-related pain."},

        {"Indigestion","Digestive","indigestion heartburn acidity bloating burping",
         "Indigestion can cause upper-abdominal discomfort, bloating or heartburn.",
         "Try smaller meals and avoid lying down immediately after eating.",
         "Seek medical advice for persistent symptoms, difficulty swallowing, unexplained weight loss or chest pain."},

        {"Diarrhoea","Digestive","diarrhea diarrhoea loose stool watery motions",
         "Diarrhoea causes frequent loose or watery stools and can lead to dehydration.",
         "Drink fluids; oral rehydration solution can replace lost water and salts.",
         "Seek care for blood in stool, severe pain, dehydration, high fever or symptoms that persist."},

        {"Constipation","Digestive","constipation hard stool difficult bowel movement",
         "Constipation means bowel movements are less frequent or harder to pass than usual.",
         "Drink enough fluids, eat fibre-containing foods and stay gently active if able.",
         "Get medical advice for severe pain, vomiting, blood in stool or a sudden persistent change."},

        {"Nausea and vomiting","Digestive","nausea vomiting vomit sick queasy",
         "Nausea and vomiting can occur with infections, food-related illness, migraine and other conditions.",
         "Take small frequent sips of fluid; avoid large meals until settled.",
         "Urgent help for blood or green vomit, severe pain, confusion or signs of dehydration."},

        {"Acid reflux","Digestive","acid reflux gerd heartburn sour taste",
         "Acid reflux happens when stomach contents move back towards the food pipe.",
         "Try smaller meals and avoid lying down soon after eating.",
         "Seek care for difficulty swallowing, repeated vomiting, unexplained weight loss or chest pain."},

        {"Back pain","Musculoskeletal","back pain lower back spine strain",
         "Back pain can follow muscle strain, posture or other causes.",
         "Avoid movements that worsen pain; gentle everyday movement may be helpful if comfortable.",
         "Urgent assessment for new leg weakness, numbness around the groin, or loss of bladder/bowel control."},

        {"Muscle strain","Musculoskeletal","muscle strain pulled muscle soreness sprain",
         "A muscle strain is an injury to muscle fibres, often after unusual effort.",
         "Rest from painful activity and use a wrapped cool pack for short periods if helpful.",
         "Get assessed for severe pain, major swelling, inability to use the area or suspected serious injury."},

        {"Minor burn","First aid","burn scald hot water kitchen",
         "A minor burn affects the skin after contact with heat or a hot liquid.",
         "Cool the area under cool running water for 20 minutes. Remove nearby jewellery; do not apply ice, butter or creams.",
         "Get urgent help for large, deep, chemical or electrical burns, or burns to the face, hands, genitals or major joints."},

        {"Minor cut","First aid","cut scrape wound bleeding",
         "Small cuts can usually be managed with basic first aid.",
         "Apply gentle pressure with clean material, rinse with clean running water and cover with a clean dressing.",
         "Seek care if bleeding will not stop, the wound is deep, there is an embedded object or infection develops."},

        {"Nosebleed","First aid","nosebleed blood nose",
         "Nosebleeds are common and often stop with simple first aid.",
         "Sit leaning forward and pinch the soft part of the nose continuously for 10-15 minutes; breathe through the mouth.",
         "Seek urgent help for heavy bleeding, faintness, injury or bleeding that does not stop after sustained pressure."},

        {"Sprain","Musculoskeletal","sprain ankle twist swelling ligament",
         "A sprain is an injury to a ligament around a joint.",
         "Protect the area, rest from painful activity, use a wrapped cold pack and elevate if comfortable.",
         "Get assessed if unable to bear weight, there is deformity, numbness or severe pain."},

        {"Eye irritation","Eye health","eye irritation red itchy eyes dust",
         "Eye irritation can result from dust, dryness, allergy or infection.",
         "Avoid rubbing; rinse with clean water if dust has entered the eye.",
         "Urgent assessment for eye pain, vision changes, chemical exposure or significant injury."},

        {"Pink eye","Eye health","conjunctivitis pink eye red eye discharge",
         "Conjunctivitis causes redness and sometimes discharge or irritation.",
         "Wash hands, avoid sharing towels and avoid touching the eyes.",
         "Seek care for eye pain, light sensitivity, vision changes or symptoms in a newborn."},

        {"Earache","ENT","earache ear pain infection",
         "Ear pain can be caused by infection, pressure or irritation.",
         "Avoid putting objects or unprescribed drops into the ear.",
         "Seek care for swelling behind the ear, discharge, hearing loss, high fever or severe pain."},

        {"Toothache","Dental","toothache tooth pain cavity gum",
         "Tooth pain can be caused by decay, gum problems or dental infection.",
         "Keep the area clean and arrange a dental assessment.",
         "Facial/neck swelling, fever with swelling or trouble swallowing/breathing needs urgent care."},

        {"Sleep difficulties","Wellbeing","sleep insomnia cannot sleep tired",
         "Sleep difficulties can be related to routine, stress, environment or health conditions.",
         "Keep a regular sleep schedule, reduce late caffeine and make the room comfortable.",
         "Speak with a healthcare professional if sleep problems persist or affect daily life."},

        {"Stress","Wellbeing","stress overwhelmed pressure anxious",
         "Stress is the body's response to demands and can affect mood, sleep and concentration.",
         "Try breaking tasks into smaller steps, taking a short pause and speaking with someone trusted.",
         "Seek professional support if stress feels unmanageable or disrupts daily life."},

        {"Anxiety","Wellbeing","anxiety anxious worry panic nervous",
         "Anxiety can involve persistent worry, tension or episodes of intense fear.",
         "Try slow comfortable breathing, grounding and talking with a trusted person.",
         "A professional can help if anxiety is persistent, intense or interfering with everyday activities."},

        {"Low mood","Wellbeing","sad low mood depression hopeless",
         "Low mood can happen for many reasons; persistent symptoms deserve support.",
         "Talk with someone you trust and keep manageable routines such as meals, rest and gentle activity.",
         "If you may be in immediate danger or cannot stay safe, tell a trusted person now and contact local emergency support."},

        {"Menstrual cramps","Women's health","period cramps menstrual pain menstruation",
         "Menstrual cramps are common and can cause lower-abdominal pain around a period.",
         "A warm pack and rest may help. Track symptoms and discuss recurring severe pain with a clinician.",
         "Seek care for sudden severe pain, fainting, fever or unusually heavy bleeding."},

        {"Sunburn","Skin","sunburn red skin sun exposure",
         "Sunburn is skin inflammation after too much ultraviolet (UV) exposure. Strong sunlight can be a concern in the UAE throughout the year.",
         "Move out of the sun, cool the skin with a cool shower or cloth and drink fluids.",
         "Seek care for blistering over a large area, fever, confusion or signs of heat illness."},

        {"Eczema","Skin","eczema itchy dry rash dermatitis",
         "Eczema causes dry, itchy and inflamed skin that can flare over time.",
         "Use a fragrance-free moisturiser and avoid known irritants.",
         "Seek care for painful, spreading, infected-looking skin or symptoms that do not improve."},

        {"Acne","Skin","acne pimples spots blackheads",
         "Acne occurs when hair follicles become blocked and inflamed.",
         "Use gentle skin care and avoid picking or harsh scrubbing.",
         "A clinician can help with persistent, painful or scarring acne."},

        {"Urinary symptoms","Urinary","urine burning urination uti frequent pee",
         "Burning or frequent urination can have several causes, including urinary infection.",
         "Drink fluids and arrange medical advice rather than self-diagnosing.",
         "Urgent assessment for fever with back/side pain, vomiting, pregnancy or inability to urinate."},

        {"Diabetes information","Chronic conditions","diabetes blood sugar glucose insulin",
         "Diabetes affects how the body regulates blood glucose and needs an individual care plan.",
         "Follow the care plan from your diabetes team and do not change medicines based on this assistant.",
         "Confusion, unconsciousness or severe illness needs emergency help. Follow your clinician's emergency plan."},

        {"High blood pressure","Chronic conditions","hypertension high blood pressure bp",
         "High blood pressure often has no symptoms and is measured with a validated device.",
         "Use correct measurement technique and discuss readings with a healthcare professional.",
         "Chest pain, severe breathlessness, weakness or sudden vision/speech changes need emergency assessment."},

        {"Chickenpox","Infections","chickenpox itchy spots blisters varicella",
         "Chickenpox is a contagious viral infection that causes an itchy rash and fever.",
         "Avoid contact with people at higher risk and ask a clinician about isolation and care.",
         "Seek prompt medical advice for breathing difficulty, confusion, severe headache or a high-risk patient."},

        {"Measles","Infections","measles rash fever cough red eyes",
         "Measles is a highly contagious viral infection that can cause fever, cough and rash.",
         "Call a clinic before visiting so they can reduce exposure to others.",
         "Seek urgent care for breathing difficulty, dehydration, confusion or severe illness."},

        {"COVID-19","Respiratory","covid coronavirus covid19 fever cough loss smell",
         "COVID-19 is a viral infection that can cause respiratory and other symptoms.",
         "Rest, drink fluids and follow current local public-health guidance.",
         "Seek urgent care for breathing difficulty, persistent chest pain, confusion or bluish/grey lips."},

        {"Food poisoning","Digestive","food poisoning contaminated food vomiting diarrhoea",
         "Foodborne illness can cause nausea, vomiting, diarrhoea and stomach cramps.",
         "Take small frequent sips of fluid; oral rehydration solution may help.",
         "Get medical advice for blood in stool, high fever, severe dehydration or symptoms in a vulnerable person."},

        {"Motion sickness","General","motion sickness travel car nausea dizzy",
         "Motion sickness can cause nausea, dizziness and sweating during travel.",
         "Look at a stable distant point, get fresh air and avoid reading while moving.",
         "Seek care if symptoms occur outside travel, are severe or persist."},

        {"Dizziness","General","dizziness dizzy lightheaded vertigo balance",
         "Dizziness can mean lightheadedness or a spinning sensation and has many possible causes.",
         "Sit or lie somewhere safe and avoid driving until it passes.",
         "Emergency help for fainting, chest pain, severe headache, weakness, speech difficulty or trouble walking."},

        {"Ear infection","ENT","ear infection otitis fever earache",
         "An ear infection can cause pain, fever or temporary hearing changes.",
         "Keep the ear dry and seek advice if symptoms are significant or persistent.",
         "Urgent care for swelling behind the ear, severe headache, stiff neck or a very unwell child."},

        {"Allergic rhinitis","Allergy","hay fever allergic rhinitis pollen sneezing",
         "Allergic rhinitis can cause sneezing, itchy eyes and a runny or blocked nose.",
         "Reduce exposure to triggers and consider discussing options with a pharmacist or clinician.",
         "Breathing difficulty or throat/tongue swelling is an emergency."},

        {"Iron deficiency information","Nutrition","iron deficiency anemia anaemia tired pale iron",
         "Iron deficiency can contribute to tiredness and is confirmed with appropriate tests.",
         "Eat a varied diet; do not start iron supplements without appropriate advice.",
         "Seek assessment for severe weakness, breathlessness, fainting or ongoing blood loss."},

        {"Vitamin D information","Nutrition","vitamin d deficiency sunlight bones",
         "Vitamin D supports bone and muscle health; deficiency requires appropriate assessment.",
         "Discuss diet, safe sunlight habits and testing with a healthcare professional.",
         "Do not take high-dose supplements without professional guidance."},

        {"Healthy hydration","Prevention","water hydration drink fluids thirsty",
         "Hydration needs vary with activity, climate, age and health.",
         "Drink regularly, especially during hot or humid weather, outdoor activity and travel. Follow any fluid limits prescribed by your clinician.",
         "Confusion, fainting or inability to drink needs urgent assessment."},

        {"Heat rash","Climate","heat rash prickly heat sweat rash itchy bumps hot weather",
         "Heat rash can occur when sweat is trapped in the skin, especially in hot and humid conditions.",
         "Move to a cooler place, keep the skin cool and dry, and choose loose, breathable clothing.",
         "Seek medical advice if the rash is painful, infected-looking, widespread or not improving."},

        {"Outdoor heat safety","Prevention","outdoor heat safety hot weather exercise work sun",
         "Hot weather and humidity can make outdoor activity more demanding and increase the risk of heat illness.",
         "Prefer cooler parts of the day, take regular breaks in shade or air conditioning, and drink fluids regularly. Follow workplace or event safety instructions.",
         "Stop activity and seek help if you feel faint, confused, unusually weak or unwell. Confusion or collapse in the heat is an emergency."},

        {"Dust storm precautions","Climate","dust storm sandstorm dusty weather air quality",
         "Wind-blown dust and sand can irritate the eyes and airways, especially for people with asthma or allergies.",
         "Reduce time outdoors during dusty conditions, keep indoor spaces as dust-free as practical, and follow local public-health or weather advisories.",
         "Get urgent help for severe breathing difficulty, chest tightness that is worsening or blue/grey lips."},

        {"Travel health basics","Prevention","travel health trip travel vaccines medicines insurance",
         "Travel can affect sleep, hydration, meals and access to regular healthcare.",
         "Carry essential prescribed medicines in their original packaging, keep emergency contact details available and check your health-insurance arrangements before travel.",
         "Seek medical advice for severe or worsening symptoms. In an emergency in the UAE, call 998 for an ambulance."},

        {"Heart attack warning signs","Emergency","heart attack cardiac emergency chest pressure heart symptoms",
         "A heart attack is a medical emergency. Warning signs can include chest pressure or pain, breathlessness, sweating, nausea or discomfort in the arm, back, neck or jaw.",
         "If a heart attack is suspected, call UAE ambulance services at 998 immediately. Do not drive yourself; follow the emergency call handler's instructions.",
         "Emergency now. Do not wait for symptoms to pass or rely on this program."},

        {"Stroke warning signs","Emergency","stroke FAST face drooping arm weakness speech sudden vision",
         "A stroke is a medical emergency. Warning signs can include sudden facial drooping, weakness on one side, speech difficulty, vision changes or loss of balance.",
         "Call UAE ambulance services at 998 immediately. Note when the symptoms started and follow the emergency call handler's instructions.",
         "Emergency now, even if the symptoms improve. Do not wait for an online response."},

        {"Healthy eating","Nutrition","nutrition diet balanced food vegetables fruit",
         "A balanced eating pattern includes a variety of foods and supports general health.",
         "Aim for variety across vegetables, fruits, grains, protein foods and suitable fluids.",
         "For individual dietary needs or medical conditions, ask a qualified clinician or dietitian."}
    };
}

// Terminal UI
const string RESET = "\033[0m";
const string TEAL = "\033[36m";
const string GREEN = "\033[32m";
const string GOLD = "\033[33m";
const string WHITE = "\033[97m";
const string RED = "\033[31m";

void showDashboard(size_t topicCount) {
    cout << "\n" << TEAL;
    cout << "+----------------------------------------------------------+\n";
    cout << "|                 HEALAURA  |  DUBAI                       |\n";
    cout << "|          HEALTH INFORMATION & WELLBEING                  |\n";
    cout << "+----------------------------------------------------------+\n";
    cout << RESET;
    cout << GREEN << "  Marhaba! Your health information companion.\n" << RESET;
    cout << "  Library: " << topicCount << " topics  |  Mode: Offline  |  UAE\n";
    cout << "\n" << GOLD << "  MAIN MENU\n" << RESET;
    cout << "  [1] Ask a health question\n";
    cout << "  [2] Browse health topics\n";
    cout << "  [3] Dubai / UAE emergency contacts\n";
    cout << "  [4] Recent question history\n";
    cout << "  [5] Help and example questions\n";
    cout << "  [6] Clear session history\n";
    cout << "  [0] Exit HealAura\n";
    cout << "\n  Or type a health question directly.\n";
    cout << TEAL << "------------------------------------------------------------\n" << RESET;
}

int main() {
    vector<Topic> database = topics();
    string input;
    if (!getline(cin, input)) return 0;

    const string question = lowerText(input);
    const vector<string> queryWords = tokenize(question);

    if (question == "dubai" || question == "contacts" ||
        question == "emergency" || question == "emergency contacts" ||
        question == "dubai emergency contacts" ||
        question == "uae emergency contacts") {
        showDubaiContacts();
        return 0;
    }

    if (question == "help") { showHelp(); return 0; }
    if (question == "topics" || question == "list topics") {
        showTopics(database);
        return 0;
    }

    if (emergencyNow(question)) {
        cout << "URGENT MEDICAL SAFETY MESSAGE\n"
             << "This could be a medical emergency. Call UAE ambulance services at 998 now.\n"
             << "Ask someone nearby to help. Do not wait for this program.\n";
        return 0;
    }

    if (wellbeingConcern(question)) {
        cout << "You deserve support right now. Please tell a parent, guardian, trusted adult or someone nearby, and stay with them.\n"
             << "If you may be in immediate danger, call UAE ambulance services at 998 or go to an emergency department with support.\n";
        return 0;
    }

            if (containsWord(queryWords, "hello") || containsWord(queryWords, "hi") ||
        containsWord(queryWords, "hey") || containsWord(queryWords, "howdy") ||
        containsWord(queryWords, "hola") || containsWord(queryWords, "bonjour") ||
        containsWord(queryWords, "ciao") || containsWord(queryWords, "guten") ||
        containsWord(queryWords, "shalom") || containsWord(queryWords, "aloha") ||
        containsWord(queryWords, "marhaba") || containsWord(queryWords, "ahlan") ||
        containsWord(queryWords, "salam") || containsWord(queryWords, "salaam") ||
        containsWord(queryWords, "namaste") || containsWord(queryWords, "nihao") ||
        containsWord(queryWords, "annyeong") || containsWord(queryWords, "ohayo") ||
        containsWord(queryWords, "ohayou") || containsWord(queryWords, "konbanwa") ||
        containsWord(queryWords, "konichiwa") || containsWord(queryWords, "konnichiwa") ||
        containsPhrase(question, {"good morning", "good afternoon", "good evening",
            "assalamu alaikum", "as salamu alaykum", "ni hao", "how are you"})) {
        cout << "Ahlan! I can help with general health information. What would you like to understand?\n";
        return 0;
    }

    if (containsWord(queryWords, "thanks") || containsWord(queryWords, "thank")) {
        cout << "You're welcome. Stay well!\n";
        return 0;
    }

        if (containsPhrase(question, {"your name", "who are you"})) {
        cout << "I'm HealAura Dubai, an offline health-information assistant.\n";
        return 0;
    }

    if (answerGeneralQuestion(question)) return 0;

    if (containsWord(queryWords, "insurance") ||
        containsWord(queryWords, "coverage")) {
        cout << "Health-insurance benefits and clinic networks differ by policy. Check your insurer's member card or contact the insurer before a routine appointment. Do not delay emergency care while checking insurance details.\n";
        return 0;
    }

    if (question == "doctor" || question == "clinic" ||
        question == "hospital" ||
        containsPhrase(question, {"find a doctor", "find doctor",
            "need a doctor", "book a doctor", "clinic near me",
            "hospital near me", "contact dha", "dha contact number"})) {
        cout << "For routine healthcare in Dubai, contact a licensed healthcare provider. DHA general enquiries: 800 342 (800 DHA). For emergencies, call 998.\n";
        return 0;
    }

    const string topicQuery = removeDeniedSymptoms(question);
    const int topicIndex = findBestTopic(database, topicQuery);

    if (topicIndex >= 0) {
        showTopic(database[static_cast<size_t>(topicIndex)]);
    } else {
                cout << "I’m not quite sure which topic you mean. Try describing it in a few words, such as 'migraine', 'dust allergy' or 'heat exhaustion'.\n"
             << "Type 'topics' to browse the health library, or 'dubai' for UAE contacts.\n"
             << "For personal symptoms, a qualified healthcare professional can give advice specific to you.\n";
    }
    return 0;
}