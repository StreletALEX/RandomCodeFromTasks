using UnityEngine;
using UnityEngine.UI;
using System.Diagnostics;
using System.IO;

public class RunPythonScript : MonoBehaviour
{
    // Reference to the button in the Unity Inspector
    [SerializeField] private Button runButton;

    // Path to the Python executable (modify based on your system)
    private string pythonPath = "python"; // Use "python3" on some systems or full path like "C:\\Python39\\python.exe"
    // Path to the Python script (relative to the Unity project folder)
    private string pythonScriptPath = Path.Combine(Application.dataPath, "voice.py");

    void Start()
    {
        // Ensure the button is assigned and add a listener
        if (runButton != null)
        {
            runButton.onClick.AddListener(RunPython);
        }
        else
        {
            UnityEngine.Debug.LogError("Button reference not set in Inspector!");
        }

        // Verify if Python script exists
        if (!File.Exists(pythonScriptPath))
        {
            UnityEngine.Debug.LogError($"Python script not found at: {pythonScriptPath}");
        }
    }

    void RunPython()
    {
        try
        {
            // Set up the process to run the Python script
            ProcessStartInfo startInfo = new ProcessStartInfo();
            startInfo.FileName = pythonPath;
            startInfo.Arguments = $"\"{pythonScriptPath}\"";
            startInfo.UseShellExecute = false;
            startInfo.RedirectStandardOutput = true;
            startInfo.RedirectStandardError = true;
            startInfo.CreateNoWindow = true;

            using (Process process = new Process())
            {
                process.StartInfo = startInfo;
                process.Start();

                // Read output and errors
                string output = process.StandardOutput.ReadToEnd();
                string error = process.StandardError.ReadToEnd();
                process.WaitForExit();

                // Log results to Unity Console
                if (!string.IsNullOrEmpty(output))
                {
                    UnityEngine.Debug.Log("Python Output: " + output);
                }
                if (!string.IsNullOrEmpty(error))
                {
                    UnityEngine.Debug.LogError("Python Error: " + error);
                }
            }
        }
        catch (System.Exception ex)
        {
            UnityEngine.Debug.LogError("Error running Python script: " + ex.Message);
        }
    }
}