# BlackLawAI

**BlackLawAI9 — a legal intelligence and case-analysis engine (v9.1).**

Organize a case into facts, issues, evidence, and timelines — then analyze
it. Jurisdiction defaults to Michigan / United States and can be changed
from the menu.

## What it does

- Create case files with a name, number, and jurisdiction
- Add legal issues (tracked as Under Review), evidence items, and timeline events
- Analyze the latest case: issues, evidence, and timeline in one report
- A legal research framework (identify the question, find the law, compare the facts, record what is missing)
- An assistant that answers questions about rights, evidence, and cases — with a clear note that this is legal information, not a verified legal opinion. It also answers about contracts, courts, lawyers, deadlines, jurisdiction, settlement, appeals, and the research framework; about your latest case (ask "tell me about my case"); and about Saul's whole ecosystem (FoxMail, CALL-VARS, the three-leg hub at 71 of 71, 2ndOpinionAIDR, Call_VarsAI14, GeoFenceAI, WebsiteEngineeringSite, Ascension Engine, New Jerusalem AI, OmniWeaver). It has opinions — ask it which project is the best showcase. It remembers facts across sessions (`remember ...`, recalled with `what do you remember`, stored in `blacklaw_memory.txt`), and anything it does not know gets "I do not know that yet. I will not guess." It has no network in this console build, so it says so plainly instead of inventing news or weather. Type `done` to return to the menu.

Menu: `1` introduce, `2` change jurisdiction, `3` create case file,
`4` add legal issue, `5` add evidence, `6` add timeline event,
`7` analyze latest case, `8` legal research framework, `9` ask BlackLawAI9,
`0` exit.

## Build and run

Requires C++17. With Visual Studio, open `BlackLawAI.sln` and build
Debug x64. Or with g++:

```sh
g++ -std=c++17 -Wall -Wextra -o BlackLawAI BlackLawAI.cpp
./BlackLawAI
```

## Continuous integration

`.github/workflows/build-and-test.yml` builds Debug x64 with MSBuild and
runs a scripted menu session, checking the banner, case creation,
analysis, and clean shutdown. It also runs daily at 06:00 UTC.
