# DockingApp

![Docking App](dockingApp.gif)

**DockingApp** is a demo application that dynamically loads **visual or core plugins**. Users can develop their own Qt C++ plugins, following their desired logic and functionality.

## Features

- Dynamic plugin loading at runtime
- Standalone plugin architecture
- Flexible container positioning and window indexing
- Easily extendable by user-created plugins

## How to Use

1. **Create Plugins**  
   - Write your Qt C++ plugin as a standalone code module.  
   - Ensure it is self-contained and implements the expected plugin interface.

2. **Place Plugins**  
   - Copy your compiled plugin files (`.dll` on Windows, `.so` on Linux) into the folder:  
     ```
     plugins/common 
     ```  
   - **Note:** The plugin folder path can be changed by updating the `plugins.conf` file. Make sure the path you specify matches where your plugins are located.

3. **Configure Plugins**  
   - Copy `plugins.conf` from the `manifest` folder.  
   - Edit it to reference your plugins:  
     - Select the position in the container  
     - Set the container name  
     - Assign a window index  

4. **Launch the Application**  
   - Run `DockingApp.exe`.  
   - The application will dynamically load all plugins defined in `plugins.conf`.

## Tips

- Ensure your plugin implements the required interface to avoid loading errors.  
- Visual plugins can include UI components; core plugins can provide logic or services.  
- The `plugins.conf` file determines the layout and order of plugins inside the app.  

## Example Folder Structure
DockingApp/

├── DockingApp.exe

├── plugins/

│ └── common/

│ ├── myPlugin.dll

│ └── anotherPlugin.dll

└── plugins.conf

