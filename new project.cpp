# Offline STEM PWA – Coding & Architecture Diagrams

> A compact, developer-ready blueprint with architecture, data flow, state machines, and sequence diagrams for the rural STEM learning app.

---

## 1) System Context (High-Level Architecture)

```mermaid
graph TD
  subgraph UserDevices[Student/Teacher Phones (Low-end Android, 1GB RAM)]
    PWA[PWA Frontend (HTML/CSS/JS + Phaser)]
    SW[Service Worker]
    DB[(IndexedDB/PouchDB)]
  end

  subgraph SchoolLAN[Optional School LAN]
    RPi[(Local Server - Raspberry Pi)]
    Couch[CouchDB/Node API]
    SMB[USB/SD Card Share]
  end

  subgraph Cloud[Occasional Internet]
    CloudDB[(Cloud CouchDB/DB + Storage)]
    CMS[Content Builder/Pack Publisher]
  end

  PWA <--> SW
  SW <--> DB
  PWA <--> DB

  RPi --- Couch
  CloudDB --- CMS

  SW ==> |download/import| Packs[[Content Packs (.zip/.pack)]]
  Packs -.USB/SD/BT.- PWA

  DB <--> |sync when online| CloudDB
  DB <--> |sync over LAN| Couch

  Teacher[Teacher Dashboard] --> PWA
  Student[Students (6–12)] --> PWA
```

---

## 2) Client-Side Component Diagram

```mermaid
graph LR
  subgraph PWA
    UI[UI Layer (Svelte/React or Vanilla + Tailwind)]
    Game[Game Engine (Phaser.js)]
    I18n[i18n Module (en/hi/bn/mr JSON)]
    Quiz[Quiz Engine]
    Sim[Simulations (Physics, Chem, Logic)]
    Gfx[Asset Loader]
    Reports[Reports & PDF Generator]
    Auth[Light Auth (local profile, no password)]
  end

  SW[Service Worker]
  Store[(IndexedDB/PouchDB Stores)]
  Sync[Sync Manager]
  Pack[Pack Manager]

  UI <--> Quiz
  UI <--> Sim
  UI <--> Reports
  UI --> I18n
  Game <--> Gfx

  Quiz <--> Store
  Sim <--> Store
  Reports --> Store
  Auth --> Store

  SW <--> Gfx
  SW <--> Pack
  Pack <--> Store
  Sync <--> Store
```

---

## 3) Data Model (ER Diagram)

```mermaid
erDiagram
  USER ||--o{ SESSION : has
  USER {
    string id PK
    string name
    string role  // student | teacher
    string grade // 6-12
    string lang  // en|hi|bn|mr
  }
  SESSION {
    string id PK
    date startedAt
    number durationMin
    string userId FK
  }
  TOPIC ||--o{ LEVEL : contains
  TOPIC {
    string id PK
    string name // e.g., Motion
    string grade
  }
  LEVEL ||--o{ ACTIVITY : contains
  LEVEL {
    string id PK
    string topicId FK
    number order
    string type // quiz|sim|puzzle
    json meta
  }
  ACTIVITY ||--o{ ATTEMPT : played
  ACTIVITY {
    string id PK
    string levelId FK
    json content // questions, params
  }
  ATTEMPT {
    string id PK
    string activityId FK
    string userId FK
    number score
    number timeSec
    json detail // answers, errors
    date at
  }
  BADGE {
    string id PK
    string name
    string rule // e.g., 3 perfect scores
  }
  USER ||--o{ BADGE : earns
```

---

## 4) Service Worker Cache – State Machine

```mermaid
stateDiagram-v2
  [*] --> Idle
  Idle --> Install : first load
  Install --> Activate : precache core shell
  Activate --> Ready
  Ready --> FetchCache : request asset/content
  FetchCache --> ServeFromCache : hit
  FetchCache --> FetchNetwork : miss
  FetchNetwork --> UpdateCache : store
  UpdateCache --> ServeFromCache
  Ready --> ImportPack : user adds .pack/.zip
  ImportPack --> ValidatePack
  ValidatePack --> StoreContent : ok
  ValidatePack --> Error : invalid
  StoreContent --> Ready
  Error --> Ready
```

---

## 5) Content Pack Lifecycle – Sequence

```mermaid
sequenceDiagram
  participant T as Teacher/Student
  participant P as PWA (Pack Manager)
  participant SW as Service Worker
  participant DB as IndexedDB

  T->>P: Select "Import Pack" (from SD/USB/BT file)
  P->>SW: postMessage(fileHandle)
  SW->>P: validate(manifest.json checksum)
  P->>DB: store(topic, levels, activities, assets)
  DB-->>P: ok
  P->>T: Pack installed (topics appear offline)
```

---

## 6) Progress Sync (Optional LAN/Cloud) – Sequence

```mermaid
sequenceDiagram
  participant App as PWA
  participant Sync as Sync Manager
  participant Local as RPi CouchDB (optional)
  participant Cloud as Cloud DB

  App->>Sync: triggerSync()
  Sync->>Local: if LAN available, push/pull changes
  Local-->>Sync: 200 OK
  Sync->>Cloud: if Internet, replicate
  Cloud-->>Sync: 200 OK
  Sync-->>App: merged, resolve conflicts (last-write-wins + logs)
```

---

## 7) Gameplay (Physics Motion Example) – Sequence

```mermaid
sequenceDiagram
  participant UI as UI
  participant Game as Phaser Scene
  participant Phys as Physics Engine
  participant Store as IndexedDB

  UI->>Game: startLevel(levelId)
  Game->>Store: load params (angle, gravity, friction)
  Store-->>Game: params
  Game->>Phys: simulate(drop, angle)
  Phys-->>Game: landingX
  UI->>Game: student predictionX
  Game->>UI: show result + stars
  Game->>Store: save attempt (score, time, error)
```

---

## 8) Minimal Pack Format (manifest.json)

```json
{
  "packId": "class7-physics-motion-pack1",
  "version": 1,
  "lang": ["en", "hi", "bn", "mr"],
  "topics": [
    {
      "id": "motion",
      "name": {"en": "Motion", "hi": "???"},
      "levels": [
        {
          "id": "motion-l1",
          "type": "sim",
          "assets": ["/assets/ball.png", "/assets/ramp.png"],
          "content": {
            "params": {"g": 9.8, "angleDeg": [
```

