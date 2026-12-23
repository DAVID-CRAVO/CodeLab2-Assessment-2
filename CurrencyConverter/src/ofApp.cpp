#include "ofApp.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>

using namespace std;


// APPLICATION SETUP

void ofApp::setup() {
    // Listen for asynchronous API responses
    ofRegisterURLNotification(this);

    ofSetWindowTitle("Currency Converter");
    ofSetFrameRate(60);
    ofBackground(12, 16, 24);

    // Position and size of GUI elements
    amountBox.set(130, 145, 540, 50);
    baseBox.set(130, 235, 230, 45);
    targetBox.set(440, 235, 230, 45);
    swapButton.set(375, 235, 50, 45);
    convertButton.set(130, 310, 540, 50);
    resetButton.set(550, 75, 120, 35);

    // Load fonts in different sizes
    normalFont.load(OF_TTF_SANS, 12);
    titleFont.load(OF_TTF_SANS, 18);
    resultFont.load(OF_TTF_SANS, 28);

    // Load the private API key
    apiKey = ofBufferFromFile("api_key.txt").getText();

    // Remove unwanted spaces and line breaks
    size_t first = apiKey.find_first_not_of(" \t\r\n");
    size_t last = apiKey.find_last_not_of(" \t\r\n");

    if (first != string::npos) {
        apiKey = apiKey.substr(first, last - first + 1);
    }
    else {
        apiKey.clear();
    }

    if (apiKey.empty()) {
        statusMessage = "API key missing. Check api_key.txt.";
        hasError = true;
    }
}


// UPDATE FUNCTION

void ofApp::update() {
    updateLayout();
}

// Calculate the scale and centre the interface
void ofApp::updateLayout() {
    float scaleX = ofGetWidth() / designWidth;
    float scaleY = ofGetHeight() / designHeight;
    uiScale = std::max(0.001f, std::min(scaleX, scaleY));
    offsetX = (ofGetWidth() - designWidth * uiScale) / 2;
    offsetY = (ofGetHeight() - designHeight * uiScale) / 2;
}

// Convert window mouse coordinates into design coordinates
float ofApp::localMouseX() {
    return (ofGetMouseX() - offsetX) / uiScale;
}

float ofApp::localMouseY() {
    return (ofGetMouseY() - offsetY) / uiScale;
}

// DRAW THE APPLICATION

void ofApp::draw() {

    // Background
    ofBackground(12, 16, 24);
    updateLayout();

    // Save drawing coordinates and scale the interface
    ofPushMatrix();
    ofTranslate(offsetX, offsetY);
    ofScale(uiScale, uiScale);

    // Main application container
    ofSetColor(27, 36, 49);
    ofDrawRectRounded(100, 40, 600, 520, 15);

    // Application title
    ofSetColor(50, 205, 50);
    titleFont.drawString("CURRENCY CONVERTER", 130, 85);

    ofSetColor(160, 170, 185);
    normalFont.drawString(
        "Live exchange rate calculator", 130, 105
    );

    // Reset button
    drawButton(resetButton, "RESET");

    // Amount label
    ofSetColor(255);
    normalFont.drawString("AMOUNT", 130, 135);

    // Highlight the input box when selected
    if (inputActive) {
        ofSetColor(50, 205, 50);
    }
    else {
        ofSetColor(65, 75, 90);
    }

    ofDrawRectRounded(
        amountBox.x - 2,
        amountBox.y - 2,
        amountBox.width + 4,
        amountBox.height + 4,
        8
    );

    // Amount input background
    ofSetColor(40, 50, 65);
    ofDrawRectRounded(
        amountBox.x,
        amountBox.y,
        amountBox.width,
        amountBox.height,
        8
    );

    // Display the amount entered
    ofSetColor(255);

    string displayedInput = amountInput;

    if (inputActive) {
        displayedInput += "|";
    }

    normalFont.drawString(displayedInput, 150, 175);

    // Currency labels
    normalFont.drawString("FROM", 130, 225);
    normalFont.drawString("TO", 440, 225);

    // Currency dropdown menus
    drawDropdown(baseBox, baseCurrency);
    drawDropdown(targetBox, targetCurrency);

    // Swap and convert buttons
    drawButton(swapButton, "<->");
    // Display loading state while retrieving data
    if (isLoading) {
    drawButton(convertButton, "LOADING...");
    }
    else {
    drawButton(convertButton, "CONVERT CURRENCY");
    }

    // Result container
    ofSetColor(20, 30, 41);
    ofDrawRectRounded(130, 385, 540, 115, 10);

    ofSetColor(180, 190, 205);
    normalFont.drawString("CONVERTED AMOUNT", 150, 410);

    // Display the conversion result
    ofSetColor(50, 205, 50);

    if (hasResult) {

        string result =
            ofToString(convertedAmount, 2)
            + " " + currencies[targetCurrency];

        normalFont.drawString(result, 150, 445);

        // Display the exchange rate
        ofSetColor(180, 190, 205);

        string rateText =
            "1 " + currencies[baseCurrency]
            + " = " + ofToString(exchangeRate, 4)
            + " " + currencies[targetCurrency];

        normalFont.drawString(rateText, 150, 475);
    }
    else {
        normalFont.drawString("--", 150, 445);
    }

    // Display status or error messages
    if (hasError) {
        ofSetColor(255, 100, 100);
    }
    else {
        ofSetColor(50, 205, 50);
    }

    normalFont.drawString(statusMessage, 130, 525);

    // Application footer
    ofSetColor(130, 145, 160);
    normalFont.drawString(
        "Powered by FreeCurrencyAPI", 130, 545
    );

    // Draw dropdown options above other elements
    if (baseDropdownOpen) {
        drawCurrencyOptions(baseBox);
    }

    if (targetDropdownOpen) {
        drawCurrencyOptions(targetBox);
    }

    // Restore drawing coordinates
    ofPopMatrix();
}


// DRAW BUTTONS

void ofApp::drawButton(ofRectangle box, string label) {

    // Change colour when the mouse is hovering
    if (box.inside(localMouseX(), localMouseY())) {
        ofSetColor(130, 245, 195);
    }
    else {
        ofSetColor(50, 205, 50); 
    }

    ofDrawRectRounded(
        box.x,
        box.y,
        box.width,
        box.height,
        8
    );

    // Centre the button text
float textX = box.x + box.width / 2
    - normalFont.stringWidth(label) / 2;

float textY = box.y + box.height / 2
    + normalFont.stringHeight(label) / 2;

// Improve text contrast
ofSetColor(5, 15, 10);
normalFont.drawString(label, textX, textY);
}


// DRAW CURRENCY DROPDOWNS

void ofApp::drawDropdown(
    ofRectangle box, int selected
) {

    ofSetColor(40, 50, 65);

    ofDrawRectRounded(
        box.x,
        box.y,
        box.width,
        box.height,
        8
    );

    ofSetColor(255);

    // Display the selected currency
    normalFont.drawString(
        currencies[selected],
        box.x + 15,
        box.y + 28
    );

    // Dropdown indicator
    normalFont.drawString(
        "v",
        box.x + box.width - 25,
        box.y + 28
    );
}


// DRAW CURRENCY OPTIONS

void ofApp::drawCurrencyOptions(ofRectangle box) {

    int optionHeight = 24;

    // Loop through the currency vector
    for (int i = 0; i < currencies.size(); i++) {

        ofRectangle option(
            box.x,
            box.y + box.height + i * optionHeight,
            box.width,
            optionHeight
        );

        // Highlight the option under the mouse
        if (option.inside(localMouseX(), localMouseY())) {
            ofSetColor(65, 100, 95);
        }
        else {
            ofSetColor(35, 45, 60);
        }

        ofDrawRectangle(option);

        ofSetColor(255);

        normalFont.drawString(
            currencies[i],
            option.x + 15,
            option.y + 17
        );
    }
}


// KEYBOARD INPUT

void ofApp::keyPressed(int key) {
        // Prevent keyboard input while loading
    if (isLoading) {
        return;
    }

    // Press Enter to convert
    if (key == OF_KEY_RETURN) {

        inputActive = false;
        baseDropdownOpen = false;
        targetDropdownOpen = false;

        convertCurrency();
        return;
    }

    // Press Escape to close dropdown menus
    if (key == OF_KEY_ESC) {

        inputActive = false;
        baseDropdownOpen = false;
        targetDropdownOpen = false;

        return;
    }

    // Only accept input when the box is selected
    if (!inputActive) {
        return;
    }

    // Delete the last character
    if (key == OF_KEY_BACKSPACE) {

        if (!amountInput.empty()) {
            amountInput.pop_back();
        }
    }

    // Accept printable keyboard characters
    else if (key >= 32 && key <= 126) {

        if (amountInput.length() < 15) {
            amountInput += static_cast<char>(key);
        }
    }

    // Clear the previous conversion
    hasResult = false;
    hasError = false;
    statusMessage = "Ready to convert.";
}


// MOUSE INPUT

void ofApp::mousePressed(int x, int y, int button) {
    updateLayout();
    // Translate mouse clicks back to the original design coordinates
    float mouseX = (x - offsetX) / uiScale;
    float mouseY = (y - offsetY) / uiScale;
        // Prevent changes while loading
    if (isLoading) {
        return;
    }

    int optionHeight = 24;

    // Handle base currency selection
    if (baseDropdownOpen) {

        for (int i = 0; i < currencies.size(); i++) {

            ofRectangle option(
                baseBox.x,
                baseBox.y + baseBox.height
                    + i * optionHeight,
                baseBox.width,
                optionHeight
            );

            if (option.inside(mouseX, mouseY)) {

                baseCurrency = i;
                baseDropdownOpen = false;

                hasResult = false;
                hasError = false;
                statusMessage = "Ready to convert.";

                return;
            }
        }
    }

    // Handle target currency selection
    if (targetDropdownOpen) {

        for (int i = 0; i < currencies.size(); i++) {

            ofRectangle option(
                targetBox.x,
                targetBox.y + targetBox.height
                    + i * optionHeight,
                targetBox.width,
                optionHeight
            );

            if (option.inside(mouseX, mouseY)) {

                targetCurrency = i;
                targetDropdownOpen = false;

                hasResult = false;
                hasError = false;
                statusMessage = "Ready to convert.";

                return;
            }
        }
    }

    // Activate the amount input box
    inputActive = amountBox.inside(mouseX, mouseY);

    // Open the base currency dropdown
    if (baseBox.inside(mouseX, mouseY)) {

        baseDropdownOpen = !baseDropdownOpen;
        targetDropdownOpen = false;

        return;
    }

    // Open the target currency dropdown
    if (targetBox.inside(mouseX, mouseY)) {

        targetDropdownOpen = !targetDropdownOpen;
        baseDropdownOpen = false;

        return;
    }

    // Close dropdowns when clicking elsewhere
    baseDropdownOpen = false;
    targetDropdownOpen = false;

    // Convert button
    if (convertButton.inside(mouseX, mouseY)) {
        convertCurrency();
    }

    // Swap button
    else if (swapButton.inside(mouseX, mouseY)) {
        swapCurrencies();
    }

    // Reset button
    else if (resetButton.inside(mouseX, mouseY)) {
        resetConverter();
    }
}


// CURRENCY CONVERSION AND API INTEGRATION

void ofApp::convertCurrency() {

    hasError = false;
    hasResult = false;

    // Check for empty input
    if (amountInput.empty()) {

        statusMessage = "Error: Please enter an amount.";
        hasError = true;

        return;
    }

    double amount;

    // Validate the user's input
    try {

        size_t processedCharacters = 0;

        amount = stod(
            amountInput,
            &processedCharacters
        );

        // Reject non-numerical characters
        if (processedCharacters != amountInput.length()) {

            throw invalid_argument("Invalid amount");
        }

        // Reject negative or invalid numbers
        if (amount < 0 || !isfinite(amount)) {

            statusMessage =
                "Error: Enter a valid non-negative amount.";

            hasError = true;
            return;
        }
    }

    catch (const exception& error) {

        statusMessage =
            "Error: Enter a valid numerical amount.";

        hasError = true;
        return;
    }

    // Get the selected currencies
    string base = currencies[baseCurrency];
    string target = currencies[targetCurrency];

    // Identical currencies have an exchange rate of 1
    if (base == target) {

        exchangeRate = 1.0;
        convertedAmount = amount;

        hasResult = true;
        statusMessage = "Conversion successful.";

        return;
    }

    // Check that an API key is available
    if (apiKey.empty()) {

        statusMessage = "Error: API key is missing.";
        hasError = true;

        return;
    }

    // Construct the API request URL
    string url =
        "https://api.freecurrencyapi.com/v1/latest"
        "?apikey=" + apiKey
        + "&base_currency=" + base
        + "&currencies=" + target;

    // Store the amount for later calculation
    pendingAmount = amount;

    // Activate the loading state
    isLoading = true;
    statusMessage = "Retrieving exchange rate...";

    // Request API data without freezing the GUI
    ofLoadURLAsync(url, "currencyRequest");
}  

// HANDLE API RESPONSE
void ofApp::urlResponse(ofHttpResponse& response) {

    // Only handle our currency request
    if (response.request.name != "currencyRequest") {
        return;
    }

    isLoading = false;

    // Check for API errors
    if (response.status != 200) {
        statusMessage = "API error: Check connection or API key.";
        hasError = true;
        return;
    }

    try {

        // Read the JSON response
        ofJson data = ofJson::parse(response.data.getText());

        string target = currencies[targetCurrency];

        // Extract the exchange rate
        exchangeRate = data.at("data").at(target).get<double>();

        // Validate the exchange rate
        if (exchangeRate <= 0 || !isfinite(exchangeRate)) {
            statusMessage = "Error: Invalid exchange rate.";
            hasError = true;
            return;
        }

        // Calculate the converted amount
        convertedAmount = pendingAmount * exchangeRate;

        if (!isfinite(convertedAmount)) {
            statusMessage = "Error: Amount is too large.";
            hasError = true;
            return;
        }

        // Display the result
        hasResult = true;
        hasError = false;
        statusMessage = "Conversion successful.";
    }

    catch (const exception&) {
        statusMessage = "Error: Unable to retrieve currency data.";
        hasError = true;
    }
}

// SWAP CURRENCIES

void ofApp::swapCurrencies() {

    // Store the original base currency
    int temporaryCurrency = baseCurrency;

    // Swap the currencies
    baseCurrency = targetCurrency;
    targetCurrency = temporaryCurrency;

    // Clear the previous result
    hasResult = false;
    hasError = false;

    statusMessage = "Currencies swapped. Click Convert.";
}


// RESET THE APPLICATION

void ofApp::resetConverter() {

    amountInput = "";

    baseCurrency = 0;
    targetCurrency = 1;

    convertedAmount = 0.0;
    exchangeRate = 0.0;

    inputActive = false;
    baseDropdownOpen = false;
    targetDropdownOpen = false;

    hasResult = false;
    hasError = false;

    statusMessage = "Converter reset.";
}
