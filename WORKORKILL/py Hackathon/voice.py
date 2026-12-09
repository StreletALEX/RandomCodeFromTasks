import sounddevice as sd
import wavio
import speech_recognition as sr
 
def record_and_save_text(filename="query.txt"):
    samplerate = 16000  # rata de eșantionare (16kHz e ok pentru speech-to-text)
    duration = 10        # înregistrează 5 secunde

    print("Se înregistrează... Vorbește acum!")
    recording = sd.rec(int(samplerate * duration), samplerate=samplerate, channels=1, dtype='int16')
    sd.wait()

    # salvăm temporar în fișier WAV
    wavio.write("temp.wav", recording, samplerate, sampwidth=2)

    # folosim SpeechRecognition ca să recunoască din fișier
    recognizer = sr.Recognizer()
    with sr.AudioFile("temp.wav") as source:
        audio = recognizer.record(source)

    try:
        text = recognizer.recognize_google(audio, language="ro-RO")
        print("Text recunoscut:", text)
        with open(filename, "w", encoding="utf-8") as f:
            f.write(text)
        print(f"Textul a fost salvat în '{filename}'.")
    except sr.UnknownValueError:
        print("Nu am înțeles ce ai spus.")
    except sr.RequestError:
        print("Eroare la conectarea cu serviciul de recunoaștere vocală.")

if __name__ == "__main__":
    record_and_save_text()
