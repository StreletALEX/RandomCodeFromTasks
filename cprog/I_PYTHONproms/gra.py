import pyautogui
import time
import sys
import keyboard

# ==============================
# SAFETY
# ==============================
pyautogui.FAILSAFE = True  # mouse top-left stops everything

# ==============================
# CONFIGURATION
# ==============================

START_DELAY = 5
NOTE_DELAY = 0.12

MELODY = [
    ('normal','3'), ('normal','5'), ('normal','6'), ('normal','6'),
    ('normal','6'), ('normal','7'), ('normal','8'), ('normal','8'),
    ('normal','8'), ('normal','9'), ('normal','7'), ('normal','7'),
    ('normal','6'), ('normal','5'), ('normal','5'), ('normal','6'),

    ('normal','3'), ('normal','5'), ('normal','6'), ('normal','6'),
    ('normal','6'), ('normal','7'), ('normal','8'), ('normal','8'),
    ('normal','8'), ('normal','9'), ('normal','7'), ('normal','7'),
    ('normal','6'), ('normal','5'), ('normal','6'),

    ('normal','3'), ('normal','5'), ('normal','6'), ('normal','6'),
    ('normal','6'), ('normal','7'), ('normal','8'), ('normal','8'),
    ('normal','9'), ('normal','0'),
    ('high','4'), ('high','4'),
    ('normal','0'), ('normal','9'), ('normal','0'), ('normal','6'),

    ('normal','6'), ('normal','7'), ('normal','8'), ('normal','8'),
    ('normal','9'), ('normal','0'), ('normal','6'), ('normal','6'),
    ('normal','8'), ('normal','7'), ('normal','7'), ('normal','8'),
    ('normal','6'), ('normal','7'),

    ('normal','6'), ('normal','7'), ('normal','8'), ('normal','8'),
    ('normal','9'), ('normal','0'), ('normal','6'), ('normal','6'),
    ('normal','8'), ('normal','7'), ('normal','7'), ('normal','8'),
    ('normal','6'), ('normal','7'),

    ('normal','0'), ('high','4'),
    ('normal','0'), ('normal','0'), ('normal','0'), ('normal','0'),
    ('normal','9'),

    ('normal','9'), ('normal','8'), ('normal','7'),
    ('normal','8'), ('normal','7'), ('normal','6'),

    ('normal','9'), ('normal','8'), ('normal','7'),
    ('normal','8'), ('normal','7'), ('normal','6'),

    ('normal','6'), ('normal','7'), ('normal','8'), ('normal','9'),
    ('normal','0'), ('normal','9'), ('normal','8'), ('normal','7'),
    ('normal','8'), ('normal','9'), ('normal','0'), ('normal','9'),

    ('normal','8'), ('normal','9'), ('normal','0'),
    ('normal','9'), ('normal','8'), ('normal','7'),
    ('normal','8'), ('normal','7'), ('normal','6'),
    ('normal','6'), ('normal','7'), ('normal','5'), ('normal','6'),

    ('normal','6'), ('normal','7'), ('normal','8'), ('normal','7'),
    ('normal','8'), ('normal','9'), ('normal','8'), ('normal','9'),
    ('normal','0'), ('normal','9'), ('normal','8'), ('normal','6'),

    ('normal','6'), ('normal','7'), ('normal','8'), ('normal','9'),
    ('normal','0'), ('high','4'), ('normal','6'), ('normal','9'),
    ('normal','8'), ('normal','7'), ('normal','0'),
    ('high','4'), ('normal','0'), ('normal','0'),
    ('normal','0'), ('normal','0'), ('normal','9'),

    ('normal','9'), ('normal','8'), ('normal','7'),
    ('normal','8'), ('normal','7'), ('normal','6'),

    ('normal','9'), ('normal','8'), ('normal','7'),
    ('normal','8'), ('normal','7'), ('normal','6')
]


# ==============================
# FUNCTIONS
# ==============================

def check_escape():
    if keyboard.is_pressed('esc'):
        print("ESC pressed — exiting safely 🛑")
        sys.exit()

def play_note(octave, key):
    check_escape()

    if octave == 'high':
        pyautogui.keyDown('shift')
    elif octave == 'low':
        pyautogui.keyDown('space')

    pyautogui.press(key)

    if octave == 'high':
        pyautogui.keyUp('shift')
    elif octave == 'low':
        pyautogui.keyUp('space')


def play_melody(melody):
    for octave, key in melody:
        check_escape()
        play_note(octave, key)
        time.sleep(NOTE_DELAY)

# ==============================
# MAIN
# ==============================

print("RAFT Piano Bot 🎹")
print("ESC = Safe Quit | Mouse top-left = Emergency stop")
print(f"Starting in {START_DELAY} seconds...")
time.sleep(START_DELAY)

try:
    play_melody(MELODY)
    print("Finished playing 🎵")
except SystemExit:
    pass
except KeyboardInterrupt:
    sys.exit()
