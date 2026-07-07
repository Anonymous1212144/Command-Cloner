# Command-Cloner
Takes the command that is used to run the program and write it into a file

# Motivation
I wanted to be able to run Minecraft without having to go through the launcher or any of the slow steps involved, so all this does is clones whatever Minecraft uses to run the game and output it into a file I can run separately

# Usage
For Minecraft, rename the program to Java's name (e.g. `java.exe` for Windows) and set the `Java Executable` field to this program and run the game as normal. A new file should be generated (I called it `output.txt`) in the `Game Directory` (default should be the `.minecraft` folder) which you can name it whatever and move it wherever and when you want to launch the game, run the command in the generated file. For windows, you can rename it to e.g. `output.bat` to be able to run it just by double clicking it.


Here is a picture of the settings page:\
![Settings](settings.png)

# Notes
- This clones the entire command, so whatever you put in the rest of the settings (e.g. `JVM Arguments`) should be reflected as well.
- If you go into the generated file and change the `--username` flag you can log into offline servers as whatever name you want lol (I have not tested this, please verify), you may need to edit the `--uuid` flag as well which you can find in e.g. `https://mcuuid.net/`. I have no idea what will happen if you don't, but I think it still thinks you're the original player just with a new name, so the saves will be of your original player (and this will also break skins, as it try to find your skin but your name is wrong, confusing the server or something)
- If your perferred Java is not being used in the generated file, change the first word in the file from e.g. `java` to whatever the path of your perferred Java is
- This also does not touch the internet at all, so the authentication may expire if you run this a long time after generating it. It should not affect singleplayer but multiplayer will break
- The generated file will treat whatever directory it is in as the working directory, so things like log files will get put this file is. Most things seems to work fine from my testings, but to be safe you can leave it in `.minecraft` or clone that folder
