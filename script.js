"use strict";

const messages = document.querySelector("#messages");
const form = document.querySelector("#chat-form");
const input = document.querySelector("#question");
const sendButton = form.querySelector("button[type='submit']");

const library = [
  { keys: ["dehydration", "dehydrated"], title: "Dehydration", text: "Dehydration happens when your body loses more fluid than it takes in. Hot weather, humidity and activity can increase fluid loss. Take small, regular sips of water if you are able.\n\nSeek urgent medical care for confusion, fainting, inability to drink or very little urine." },
  { keys: ["heat exhaustion"], title: "Heat exhaustion", text: "Heat exhaustion can happen when the body overheats. Move to a cool place, loosen extra clothing, cool the skin and sip water if fully alert.\n\nConfusion, collapse, seizure or very high body temperature may indicate heat stroke: call UAE ambulance services at 998 immediately and begin cooling while waiting." },
  { keys: ["heat stroke", "heatstroke"], title: "Heat stroke", text: "Heat stroke is a life-threatening overheating emergency. Call UAE ambulance services at 998 immediately. Move the person to a cooler place and cool them with cool water or wet cloths while waiting. Do not delay for an online response." },
  { keys: ["dust allergy", "dust irritation", "dust storm", "sandstorm"], title: "Dust irritation and allergy", text: "Desert dust, sand and indoor dust can irritate the nose, eyes and airways and may trigger allergies or asthma. Reduce dust exposure, keep windows closed during dusty conditions and follow local advisories.\n\nSeek urgent help for wheezing, worsening chest tightness or trouble breathing." },
  { keys: ["migraine"], title: "Migraine", text: "Migraine can cause recurring head pain, nausea and sensitivity to light or sound. Resting in a quiet, dim room and keeping track of possible triggers may help.\n\nSeek urgent care for a new or unusually severe headache, weakness, speech difficulty or vision changes." },
  { keys: ["headache"], title: "Headache", text: "Headaches have many possible causes, including tension, dehydration, infection and migraine. Rest somewhere quiet, drink water if appropriate and note possible triggers.\n\nGet urgent help for a sudden extremely severe headache, weakness, confusion, fainting or stiff neck." },
  { keys: ["asthma", "wheezing"], title: "Asthma", text: "Asthma can cause episodes of wheezing, coughing and breathing difficulty. Follow the person's prescribed asthma action plan and avoid known triggers.\n\nCall emergency services for severe breathing difficulty, blue or grey lips, or if prescribed reliever treatment is not helping as directed." },
  { keys: ["fever", "temperature"], title: "Fever", text: "A raised body temperature is often a sign of infection or inflammation. Rest, drink fluids if appropriate and monitor how you feel.\n\nUrgent assessment is needed for confusion, seizure, stiff neck, breathing difficulty or a very unwell child." },
  { keys: ["sore throat", "throat pain"], title: "Sore throat", text: "A sore throat can be caused by viruses, irritation, dryness or sometimes bacteria. Drink fluids, rest your voice and try warm drinks if comfortable.\n\nSeek urgent care for difficulty breathing or swallowing, drooling, or rapidly worsening symptoms." },
  { keys: ["cold", "runny nose", "sneezing"], title: "Common cold", text: "A common cold is a viral infection that can cause a runny nose, congestion, sneezing and cough. Rest, drink fluids and reduce close contact while unwell.\n\nSeek medical advice for breathing difficulty, chest pain, dehydration or symptoms that are severe or worsening." },
  { keys: ["healthy hydration", "hydration", "drink water"], title: "Healthy hydration", text: "Hydration needs vary with activity, climate, age and health. Drink regularly, especially during hot or humid weather, outdoor activity and travel. Follow any fluid limits prescribed by your clinician.\n\nConfusion, fainting or inability to drink needs urgent assessment." },
  { keys: ["food allergy", "allergic reaction", "anaphylaxis"], title: "Allergic reactions", text: "Food allergies can cause symptoms ranging from itching or hives to a severe whole-body reaction. Avoid a suspected trigger until assessed and tell a trusted adult or clinician.\n\nTongue or throat swelling, breathing trouble, faintness or rapidly spreading symptoms can be anaphylaxis: use prescribed emergency medicine if available and call 998." },
  { keys: ["heart attack", "chest pain", "chest pressure"], title: "Heart attack warning signs", text: "Chest pain or pressure can be a medical emergency, especially with breathlessness, sweating, nausea or discomfort in the arm, back, neck or jaw. Call UAE ambulance services at 998 now. Do not drive yourself or wait for symptoms to pass." },
  { keys: ["stroke", "face drooping", "slurred speech"], title: "Stroke warning signs", text: "A stroke is a medical emergency. Warning signs can include sudden facial drooping, weakness on one side, speech difficulty, vision changes or loss of balance. Call UAE ambulance services at 998 immediately, even if symptoms improve. Note when they started." },
  { keys: ["flu", "influenza"], title: "Influenza (flu)", text: "Flu is a viral respiratory illness that can cause fever, aches, tiredness and cough. Rest, drink fluids and avoid close contact with others while ill.\n\nGet prompt care for breathing difficulty, chest pain, confusion or dehydration." },
  { keys: ["back pain"], title: "Back pain", text: "Back pain can follow muscle strain, posture or other causes. Avoid movements that worsen pain; gentle everyday movement may be helpful if comfortable.\n\nUrgent assessment is needed for new leg weakness, numbness around the groin, or loss of bladder or bowel control." },
  { keys: ["stomach ache", "abdominal pain"], title: "Stomach ache", text: "Abdominal pain can have many causes, from indigestion to conditions needing urgent assessment. Rest, sip fluids and note where the pain is and when it began.\n\nSeek urgent care for severe or worsening pain, fainting, blood in vomit or stool, or pregnancy-related pain." }
];

const emergencyPhrases = [
  "cant breathe", "can't breathe", "cannot breathe", "not breathing",
  "difficulty breathing", "trouble breathing", "shortness of breath",
  "unconscious", "not waking", "not responding", "severe bleeding",
  "bleeding heavily", "face drooping", "slurred speech", "one sided weakness",
  "one-sided weakness", "throat swelling", "tongue swelling", "blue lips",
  "grey lips", "gray lips", "heart attack", "stroke symptoms", "heat stroke",
  "heatstroke", "anaphylaxis", "overdose", "swallowed poison", "seizure"
];

function normalize(text) {
  return text.toLowerCase().replace(/[’']/g, "'").replace(/[^a-z0-9'\s-]/g, " ").replace(/\s+/g, " ").trim();
}

function isEducational(text) {
  return /^(what is|what are|explain|define|tell me about|information about|meaning of)\b/.test(text);
}

function answerFor(rawQuestion) {
  const question = normalize(rawQuestion);
  if (/\b(suicid|kill myself|hurt myself|self harm|self-harm|end my life|i might harm myself)\b/.test(question)) {
    return "You deserve support right now. Please tell someone you trust or someone nearby, and stay with them. If you may be in immediate danger, call UAE ambulance services at 998 or go to an emergency department with support.";
  }

  const currentContext = /\b(i have|i'm having|im having|my (dad|mum|mom|father|mother|friend|brother|sister|child|son|daughter)|someone (has|is)|right now|happening now|started just now)\b/.test(question);
  const emergency = emergencyPhrases.some(phrase => question.includes(phrase));
  if (emergency && (!isEducational(question) || currentContext)) {
    return "This could be a medical emergency. Call UAE ambulance services at 998 now. Ask someone nearby to help and follow the emergency call handler's instructions. Do not wait for this chat.";
  }

  if (/^(hi|hello|hey|marhaba|ahlan|salam|salaam|good morning|good afternoon|good evening)\b/.test(question)) {
    return "Ahlan! I can help with general health information. What would you like to understand?";
  }
  if (/\b(thanks|thank you)\b/.test(question)) return "You're welcome. Stay well!";
  if (/\b(your name|who are you)\b/.test(question)) return "I'm HealAura Dubai, an offline health-information assistant. I can share general information, but I can't diagnose or replace a healthcare professional.";
  if (["dubai", "contacts", "emergency", "emergency contacts", "dubai emergency contacts", "uae emergency contacts"].includes(question)) {
    return "DUBAI / UAE CONTACTS\nAmbulance (medical emergency): 998\nPolice: 999\nCivil Defence / Fire: 997\nDubai Health Authority general enquiries: 800 342 (800 DHA)\n\nFor an immediate medical emergency, call 998. DHA is not an emergency service.";
  }
  if (/^(help|topics|list topics)$/.test(question)) {
    return "Try asking about dehydration, heat exhaustion, dust allergy, migraine, asthma, fever, a common cold, hydration, food allergy, heart attack warning signs or stroke warning signs. Type “Dubai emergency contacts” for UAE numbers.";
  }

  const topic = library.find(item => item.keys.some(key => question.includes(key)));
  if (topic) return `${topic.title}\n${topic.text}\n\nThis is general information only, not a diagnosis or treatment plan. For personal symptoms, contact a qualified healthcare professional.`;

  return "I’m not sure which topic you mean yet. Try a short health topic such as “migraine”, “dust allergy” or “heat exhaustion”. Type “topics” for examples or “Dubai emergency contacts” for UAE numbers. For personal symptoms, contact a qualified healthcare professional.";
}

function addMessage(text, kind, animate = false) {
  const article = document.createElement("article");
  article.className = `message ${kind}-message`;
  const label = document.createElement("div");
  label.className = `message-label${kind === "assistant" ? " shimmer" : ""}`;
  label.textContent = kind === "assistant" ? "HEALAURA" : "YOU";
  const bubble = document.createElement("div");
  bubble.className = "bubble";
  article.append(label, bubble);
  messages.append(article);

  if (!animate) {
    bubble.textContent = text;
    messages.scrollTop = messages.scrollHeight;
    return Promise.resolve();
  }

  return new Promise(resolve => {
    let index = 0;
    const step = () => {
      index = Math.min(index + 4, text.length);
      bubble.textContent = text.slice(0, index);
      messages.scrollTop = messages.scrollHeight;
      if (index < text.length) window.setTimeout(step, 13);
      else resolve();
    };
    step();
  });
}

async function submitQuestion(question) {
  const cleanQuestion = question.trim();
  if (!cleanQuestion || sendButton.disabled) return;
  addMessage(cleanQuestion, "user");
  input.value = "";
  sendButton.disabled = true;
  input.disabled = true;
  await new Promise(resolve => window.setTimeout(resolve, 180));
  await addMessage(answerFor(cleanQuestion), "assistant", true);
  sendButton.disabled = false;
  input.disabled = false;
  input.focus();
}

form.addEventListener("submit", event => {
  event.preventDefault();
  submitQuestion(input.value);
});

document.querySelectorAll("[data-prompt]").forEach(button => {
  button.addEventListener("click", () => submitQuestion(button.dataset.prompt));
});
