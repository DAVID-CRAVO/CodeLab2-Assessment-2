#pragma once

#include "ofMain.h"
#include <vector>
#include <string>

class ofApp : public ofBaseApp {
public:
    // Main application functions
    void setup();
    void update();
    void draw();

    // User interaction functions
    void keyPressed(int key);
    void mousePressed(int x, int y, int button);

    // Currency converter functions
    void convertCurrency();
    void urlResponse(ofHttpResponse& response);
    void resetConverter();
    void swapCurrencies();

    // GUI functions
    void drawButton(ofRectangle box, std::string label);
    void drawDropdown(ofRectangle box, int selected);
    void drawCurrencyOptions(ofRectangle box);

private:
    // Original design dimensions and responsive scaling
    const float designWidth = 800.0f;
    const float designHeight = 600.0f;
    float uiScale = 1.0f;
    float offsetX = 0.0f;
    float offsetY = 0.0f;
    void updateLayout();
    float localMouseX();
    float localMouseY();

    // List of available currencies
    std::vector<std::string> currencies = {
        "GBP", "EUR", "USD", "JPY", "CAD",
        "AUD", "CHF", "CNY", "INR", "BRL"
    };

    // Default selected currencies
    int baseCurrency = 0;
    int targetCurrency = 1;

    // Conversion variables
    std::string amountInput = "100";
    double convertedAmount = 0.0;
    double exchangeRate = 0.0;

    // Fonts used in the application
    ofTrueTypeFont normalFont;
    ofTrueTypeFont titleFont;
    ofTrueTypeFont resultFont;

    // Application states
    bool inputActive = false;
    bool baseDropdownOpen = false;
    bool targetDropdownOpen = false;
    bool hasResult = false;
    bool hasError = false;

    // Tracks whether API data is being retrieved
    bool isLoading = false;

    // Stores the amount being converted
    double pendingAmount = 0.0;

    // API information
    std::string apiKey;
    std::string statusMessage = "Enter an amount to begin.";

    // GUI elements
    ofRectangle amountBox;
    ofRectangle baseBox;
    ofRectangle targetBox;
    ofRectangle convertButton;
    ofRectangle swapButton;
    ofRectangle resetButton;
};
