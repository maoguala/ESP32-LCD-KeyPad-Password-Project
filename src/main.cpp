#include <Arduino.h>
// Make sure to place "LiquidCrystal.cpp" and "LiquidCrystal.h" in the src folder, otherwise the compilation will fail (firmware.elf won't be generated).
#include <LiquidCrystal.h>

// LCD pin definition
const int rs = 13, rw = 12, en = 14, d4 = 25, d5 = 33, d6 = 32, d7 = 26;
LiquidCrystal lcd(rs, rw, en, d4, d5, d6, d7);

// Keypad pin definition
int rows[] = {19, 18, 5, 17};
int cols[] = {16, 4, 0, 2};
int row = 4;
int col = 4;

// Press state tracking
bool old_pressed = false, now_pressed = false;
int x = 0, y = 0;

// Keypad layout
const char keyNum[] = {
    '1', '2', '3', 'A',
    '4', '5', '6', 'B',
    '7', '8', '9', 'C',
    '*', '0', '#', 'D'};

// Password setup
const String password = "1234";
String verify_password = "";
String display_pass = "Pass:";


// Scan keypad state
bool scan()
{
  bool Pressed = false;

  for (int r = 0; r < row; r++)
  {
    // Activate one row at a time
    for (int i = 0; i < row; i++)
      digitalWrite(rows[i], HIGH);
    digitalWrite(rows[r], LOW);

    for (int c = 0; c < col; c++)
    {
      if (digitalRead(cols[c]) == LOW)
      {
        Pressed = true;
        x = r;
        y = c;
        return Pressed;
      }
    }
  }
  return Pressed;
}

// Setup
void setup()
{
  Serial.begin(115200);

  // Set pin modes
  for (int i = 0; i < row; i++)
    pinMode(rows[i], OUTPUT);

  for (int i = 0; i < col; i++)
    pinMode(cols[i], INPUT_PULLUP);

  // Initialize LCD
  lcd.begin(16, 2);
  lcd.clear();

  // The message to display
  String line = "Hi! this is a LCD & KeyPad project!";
  // Add spaces on the left to make the text "slide in" from the right
  int displayWidth = 16;
  String paddedLine = String("                ") + line;
  // 16 spaces + message
  // Slide the text from right to left
  for (int i = 0; i <= paddedLine.length() - displayWidth; i++)
  {
    lcd.setCursor(0, 0);
    // Set cursor to the first row, first column
    lcd.print(paddedLine.substring(i, i + displayWidth));
    // Display 16 characters
    delay(100);
    // Adjust speed. larger value = slower scrolling
  }
  //【 Note:substring(StartIndex, EndIndex) , Range: SI <= variable < EI 】

  delay(1000);
  lcd.clear();

  lcd.print("Ready!");
  delay(3000);
  lcd.clear();
  lcd.print(display_pass);
}

void loop()
{
  now_pressed = scan();

  // detect new press
  if (now_pressed == true && old_pressed == false)
  {
    char key = keyNum[x * 4 + y];

    // Case 1: D -> delete previous
    if (key == 'D')
    {
      if (verify_password.length() > 0)
      {
        verify_password.remove(verify_password.length() - 1);
      }
    }
    // Case 2: Add number key
    else if (key >= '0' && key <= '9')
    {
      if (verify_password.length() < 4)
      {
        verify_password += key;
      }
    }

    // Build star display
    String stars = "";
    for (int i = 0; i < verify_password.length(); i++)
    {
      stars += '*';
    }

    display_pass = "Pass:" + stars;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(display_pass);

    // Check password when 4 digits entered
    if (verify_password.length() == 4)
    {
      lcd.setCursor(0, 1);
      if (verify_password == password)
        lcd.print("PASS OK!");
      else
        lcd.print("PASS Failure!");

      delay(5000); // Show result for 5 seconds

      // Reset
      verify_password = "";
      display_pass = "Pass:";
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(display_pass);
    }

    // Update press status
    old_pressed = true;
  }
  else if (now_pressed == false)
  {
    old_pressed = false;
  }

  delay(1); // Debounce delay to prevent key bounce issues
}
