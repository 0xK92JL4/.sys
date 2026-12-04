#pragma once

#include <array>
#include <string_view>

namespace test
{
    inline constexpr std::array<std::string_view, 96> adjectives = {{
        "هادئ",       "ذهبي",    "غامض",          "سريع",       // Arabic
        "安静",       "金色",    "神秘",          "遥远",       // Chinese
        "tih",        "zlatan",  "tajanstven",    "dalek",      // Croatian
        "tichý",      "zlatý",   "tajemný",       "vzdálený",   // Czech
        "शांत",        "सुनहरा",   "रहस्यमय",        "दूर",         // Hindi
        "Silent",     "Golden",  "Mysterious",    "Distant",    // English
        "silencieux", "doré",    "mystérieux",    "lointain",   // French
        "still",      "golden",  "geheimnisvoll", "fern",       // German
        "ήσυχος",     "χρυσός",  "μυστηριώδης",   "μακρινός",   // Greek
        "שקט",        "זהוב",    "מסתורי",        "רחוק",       // Hebrew
        "hljóðlátur", "gullinn", "dularfullur",   "fjarlægur",  // Icelandic
        "静かな",     "金色の",  "神秘的な",      "遠い",       // Japanese
        "조용한",     "황금빛",  "신비로운",      "먼",         // Korean
        "stille",     "gyllen",  "mystisk",       "fjern",      // Norwegian
        "cichy",      "złoty",   "tajemniczy",    "daleki",     // Polish
        "tăcut",      "auriu",   "misterios",     "îndepărtat", // Romanian
        "тихий",      "золотой", "таинственный",  "далёкий",    // Russian
        "tichý",      "zlatý",   "tajomný",       "vzdialený",  // Slovak
        "silencioso", "dorado",  "misterioso",    "lejano",     // Spanish
        "tyst",       "gyllene", "mystisk",       "avlägsen",   // Swedish
        "เงียบสงบ",    "สีทอง",    "ลึกลับ",          "ห่างไกล",     // Thai
        "ཞི་འཇམ",      "གསེར་མདོག", "གསང་བ",         "ཐག་རིང",      // Tibetan
        "sessiz",     "altın",   "gizemli",       "uzak",       // Turkish
        "yên tĩnh",   "vàng",    "huyền bí",      "xa xôi"      // Vietnamese
    }};

    inline constexpr std::array<std::string_view, 96> nouns = {{
        "بحر",       "قمر",       "حلم",     "ظل",     // Arabic
        "海洋",      "月亮",      "梦想",    "森林",   // Chinese
        "more",      "mjesec",    "san",     "šuma",   // Croatian
        "oceán",     "měsíc",     "sen",     "les",    // Czech
        "समुद्र",      "चाँद",       "सपना",    "जंगल",    // Hindi
        "Ocean",     "Moon",      "Dream",   "Forest", // English
        "océan",     "lune",      "rêve",    "forêt",  // French
        "Ozean",     "Mond",      "Traum",   "Wald",   // German
        "ωκεανός",   "φεγγάρι",   "όνειρο",  "δάσος",  // Greek
        "אוקיינוס",  "ירח",       "חלום",    "יער",    // Hebrew
        "haf",       "tungl",     "draumur", "skógur", // Icelandic
        "海",        "月",        "夢",      "森",     // Japanese
        "바다",      "달",        "꿈",      "숲",     // Korean
        "hav",       "måne",      "drøm",    "skog",   // Norwegian
        "ocean",     "księżyc",   "sen",     "las",    // Polish
        "ocean",     "lună",      "vis",     "pădure", // Romanian
        "океан",     "луна",      "сон",     "лес",    // Russian
        "oceán",     "mesiac",    "sen",     "les",    // Slovak
        "océano",    "luna",      "sueño",   "bosque", // Spanish
        "hav",       "måne",      "dröm",    "skog",   // Swedish
        "มหาสมุทร",   "ดวงจันทร์",   "ความฝัน",  "ป่า",     // Thai
        "རྒྱ་མཚོ",      "ཟླ་བ",       "རྨི་ལམ",    "ནགས་ཚལ", // Tibetan
        "okyanus",   "ay",        "rüya",    "orman",  // Turkish
        "đại dương", "mặt trăng", "giấc mơ", "rừng"    // Vietnamese
    }};
}
