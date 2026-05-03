# VAD Camera System - Interactive Documentation

Interactive technical documentation for the Vertebral Axial Decompression (VAD) Camera medical device control system.

## Quick Start

1. Open `index.html` in any modern web browser
2. Navigate through tabs using the navigation bar
3. Interact with Mermaid diagrams using scale controls

**Note**: Internet connection required for Mermaid CDN (`cdn.jsdelivr.net`).

## Files

| File | Description |
|------|-------------|
| `index.html` | Main documentation with embedded diagrams |
| `mermaid-height-util.js` | Scaling utility and tab management |
| `README.md` | This file |

## Documentation Sections

### 📊 Overview
- System purpose and medical application
- Technology stack summary
- High-level architecture diagram

### 🏗️ Architecture
- Component descriptions
- Class responsibilities
- Sequence diagram of system interactions

### 🔄 Treatment Flow
- State machine visualization
- Treatment protocol phases
- Cycle flow diagram

### 🗄️ Data Structures
- Core data structures (sItem, sJump, sNode)
- Timer type enumerations
- Entity relationship diagram

### 🛡️ Safety
- Safety layer architecture
- Error handling flow
- Safety check descriptions

### 🚀 Deployment
- Build requirements
- Make commands
- Build pipeline diagram

## Diagram Controls

Each diagram has floating controls (top-right):

| Button | Action |
|--------|--------|
| `−` | Zoom out (decrease scale by 10%) |
| `+` | Zoom in (increase scale by 10%) |
| `⟲` | Reset to 100% |

**Scale range**: 50% to 200%

## Browser Compatibility

- Chrome 90+
- Firefox 88+
- Safari 14+
- Edge 90+

Works with `file://` protocol (no local server required).

## Troubleshooting

### Diagrams not rendering
1. Check internet connection (Mermaid CDN required)
2. Open browser console for error messages
3. Refresh the page

### Scaling issues
- Use reset button (⟲) to return to 100%
- Ensure browser zoom is at 100% (Ctrl+0)

## Generated For

- **Project**: Vertebral Axial Decompression Camera (MPP-0002220)
- **Platform**: MS-DOS / x86 bare-metal
- **Language**: C++ (pre-C++98)
- **Origin**: (c) T & R (WA), 1997
