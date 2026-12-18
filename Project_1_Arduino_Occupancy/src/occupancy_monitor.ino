#include <LiquidCrystal.h>
#include <stdlib.h>

#define MAX_CAPACITY 10
#define DEBOUNCE_INTERVAL_MS 35UL
#define DISPLAY_INTERVAL_MS 250UL

const uint8_t LCD_RS = 12;
const uint8_t LCD_ENABLE = 11;
const uint8_t LCD_D4 = 5;
const uint8_t LCD_D5 = 4;
const uint8_t LCD_D6 = 3;
const uint8_t LCD_D7 = 2;
const uint8_t ENTRY_BUTTON_PIN = 7;
const uint8_t EXIT_BUTTON_PIN = 8;
const uint8_t GREEN_LED_PIN = 9;
const uint8_t RED_LED_PIN = 10;

LiquidCrystal lcd(LCD_RS, LCD_ENABLE, LCD_D4, LCD_D5, LCD_D6, LCD_D7);

struct OccupancyRecord {
    uint8_t currentOccupancy;
    uint8_t maximumCapacity;
    unsigned long acceptedEntries;
    unsigned long acceptedExits;
    unsigned long rejectedEntries;
    unsigned long rejectedExits;
};

struct DebouncedButton {
    uint8_t pin;
    uint8_t stableState;
    uint8_t lastReading;
    unsigned long lastChangeMs;
};

OccupancyRecord *occupancy = NULL;
DebouncedButton entryButton = {ENTRY_BUTTON_PIN, HIGH, HIGH, 0UL};
DebouncedButton exitButton = {EXIT_BUTTON_PIN, HIGH, HIGH, 0UL};
unsigned long lastDisplayUpdateMs = 0UL;
bool allocationErrorReported = false;

void initializeButton(DebouncedButton *button) {
    pinMode(button->pin, INPUT_PULLUP);
    button->stableState = digitalRead(button->pin);
    button->lastReading = button->stableState;
    button->lastChangeMs = millis();
}

bool buttonPressed(DebouncedButton *button, unsigned long now) {
    uint8_t reading = digitalRead(button->pin);
    if (reading != button->lastReading) {
        button->lastReading = reading;
        button->lastChangeMs = now;
    }
    if ((unsigned long)(now - button->lastChangeMs) >= DEBOUNCE_INTERVAL_MS &&
        reading != button->stableState) {
        button->stableState = reading;
        return reading == LOW;
    }
    return false;
}

void updateLedStatus(const OccupancyRecord *record) {
    bool isFull = record->currentOccupancy >= record->maximumCapacity;
    digitalWrite(GREEN_LED_PIN, isFull ? LOW : HIGH);
    digitalWrite(RED_LED_PIN, isFull ? HIGH : LOW);
}

void updateOccupancyDisplay(const OccupancyRecord *record) {
    lcd.setCursor(0, 0);
    lcd.print("Inside: ");
    lcd.print(record->currentOccupancy);
    lcd.print("/");
    lcd.print(record->maximumCapacity);
    lcd.print("   ");
    lcd.setCursor(0, 1);
    lcd.print("Available: ");
    lcd.print(record->maximumCapacity - record->currentOccupancy);
    lcd.print("   ");
}

void printStatistics(const OccupancyRecord *record) {
    Serial.print(F("Occupancy: "));
    Serial.print(record->currentOccupancy);
    Serial.print('/');
    Serial.print(record->maximumCapacity);
    Serial.print(F(" | Available: "));
    Serial.print(record->maximumCapacity - record->currentOccupancy);
    Serial.print(F(" | Entries: "));
    Serial.print(record->acceptedEntries);
    Serial.print(F(" | Exits: "));
    Serial.print(record->acceptedExits);
    Serial.print(F(" | Rejected entry/exit: "));
    Serial.print(record->rejectedEntries);
    Serial.print('/');
    Serial.println(record->rejectedExits);
}

bool validateEntry(const OccupancyRecord *record) {
    return record != NULL && record->currentOccupancy < record->maximumCapacity;
}

bool validateExit(const OccupancyRecord *record) {
    return record != NULL && record->currentOccupancy > 0;
}

void registerEntry(OccupancyRecord *record) {
    if (!validateEntry(record)) {
        record->rejectedEntries++;
        Serial.println(F("ERROR: Entry rejected; facility is at maximum capacity."));
        return;
    }
    record->currentOccupancy++;
    record->acceptedEntries++;
    Serial.println(F("ENTRY accepted."));
    printStatistics(record);
}

void registerExit(OccupancyRecord *record) {
    if (!validateExit(record)) {
        record->rejectedExits++;
        Serial.println(F("ERROR: Exit rejected; occupancy is already zero."));
        return;
    }
    record->currentOccupancy--;
    record->acceptedExits++;
    Serial.println(F("EXIT accepted."));
    printStatistics(record);
}

void setup() {
    Serial.begin(9600);
    pinMode(GREEN_LED_PIN, OUTPUT);
    pinMode(RED_LED_PIN, OUTPUT);
    initializeButton(&entryButton);
    initializeButton(&exitButton);
    lcd.begin(16, 2);
    lcd.print(F("Occupancy boot"));

    occupancy = (OccupancyRecord *)malloc(sizeof(OccupancyRecord));
    if (occupancy == NULL) {
        lcd.clear();
        lcd.print(F("Memory error"));
        digitalWrite(GREEN_LED_PIN, LOW);
        digitalWrite(RED_LED_PIN, HIGH);
        Serial.println(F("FATAL: Could not allocate occupancy record."));
        allocationErrorReported = true;
        return;
    }

    occupancy->currentOccupancy = 0;
    occupancy->maximumCapacity = MAX_CAPACITY;
    occupancy->acceptedEntries = 0UL;
    occupancy->acceptedExits = 0UL;
    occupancy->rejectedEntries = 0UL;
    occupancy->rejectedExits = 0UL;
    lcd.clear();
    updateLedStatus(occupancy);
    updateOccupancyDisplay(occupancy);
    Serial.println(F("Smart Occupancy Monitor ready."));
    printStatistics(occupancy);
}

void loop() {
    if (occupancy == NULL) {
        if (!allocationErrorReported) {
            Serial.println(F("System unavailable: occupancy memory was not allocated."));
            allocationErrorReported = true;
        }
        return;
    }

    unsigned long now = millis();
    bool changed = false;
    if (buttonPressed(&entryButton, now)) {
        registerEntry(occupancy);
        changed = true;
    }
    if (buttonPressed(&exitButton, now)) {
        registerExit(occupancy);
        changed = true;
    }
    if (changed) {
        updateLedStatus(occupancy);
    }
    if ((unsigned long)(now - lastDisplayUpdateMs) >= DISPLAY_INTERVAL_MS) {
        updateOccupancyDisplay(occupancy);
        lastDisplayUpdateMs = now;
    }
}
