# Vite Setup Guide

## 🚀 Running the Inventory Management System with Vite

Vite is a modern build tool that provides a fast development server with hot module replacement (HMR), so your changes appear instantly as you edit files.

---

## 📋 Prerequisites

Make sure you have **Node.js** installed:
- Download from: https://nodejs.org/
- Choose the **LTS (Long Term Support)** version
- Verify installation: `node --version` and `npm --version`

---

## ⚡ Quick Start

### Step 1: Install Dependencies
Open PowerShell/Terminal in your project folder and run:
```bash
npm install
```
This creates a `node_modules` folder with Vite and other dependencies.

### Step 2: Start Development Server
```bash
npm run dev
```

**What happens:**
- Vite starts a local server (usually http://localhost:3000)
- Your browser opens automatically
- Changes to files appear instantly (hot reload)

### Step 3: Access Your App
- Open your browser to: **http://localhost:3000**
- Any changes you make to HTML, CSS, or JS will appear immediately!

### Step 4: Stop the Server
- Press **Ctrl+C** in the terminal to stop

---

## 🏗️ Build for Production

When you're ready to deploy:
```bash
npm run build
```

This creates an optimized `dist/` folder with your files ready for production.

To preview the production build locally:
```bash
npm run preview
```

---

## 📁 Project Structure

```
programming_project_1/
├── node_modules/          # Dependencies (created by npm install)
├── dist/                  # Production build (created by npm run build)
├── index.html            # Main HTML file
├── main.js               # Vite entry point
├── style.css             # Styles
├── script.js             # JavaScript logic
├── vite.config.js        # Vite configuration
├── package.json          # Project metadata & scripts
├── .gitignore            # Files to ignore in git
├── README.md             # Project documentation
├── QUICKSTART.md         # Quick start guide
└── [C++ files...]        # Backend implementation
```

---

## ⚙️ Configuration Details

### vite.config.js
```javascript
server: {
  port: 3000,              // Server runs on port 3000
  open: true,             // Auto-open browser
  strictPort: false       // Use next available port if 3000 busy
}
```

### package.json Scripts
```json
"dev": "vite"             // Start dev server
"build": "vite build"     // Build for production
"preview": "vite preview" // Preview production build
```

---

## 🔄 Hot Module Replacement (HMR)

When you edit files, Vite automatically:
- Updates CSS instantly (no reload needed)
- Updates JavaScript (with hot reload)
- Preserves your app state

No need to manually refresh the browser!

---

## 🐛 Troubleshooting

### Port Already in Use
If port 3000 is busy, Vite automatically uses the next available port (3001, 3002, etc.)

### Module Not Found Error
```bash
# Make sure node_modules exists
rm -r node_modules
npm install
```

### Clear Cache
```bash
# Remove Vite cache
rm -r node_modules/.vite
npm run dev
```

### Check Node Version
```bash
node --version  # Should be 14.0.0+
npm --version   # Should be 6.0.0+
```

---

## 📦 Adding More Dependencies

If you want to add additional packages later:
```bash
npm install [package-name]
```

For dev-only packages:
```bash
npm install --save-dev [package-name]
```

---

## 🎯 Development Workflow

1. **Start the server:**
   ```bash
   npm run dev
   ```

2. **Edit files** (HTML, CSS, JS) in your editor

3. **Watch browser** - Changes appear instantly

4. **Test features** - Add items, search, update

5. **When done, stop server:**
   ```bash
   Ctrl+C
   ```

---

## 📝 Commands Quick Reference

| Command | What it does |
|---------|-------------|
| `npm install` | Install all dependencies |
| `npm run dev` | Start development server on http://localhost:3000 |
| `npm run build` | Create optimized production build in `dist/` |
| `npm run preview` | Preview the production build locally |

---

## 🌐 Accessing Your App

### Local Development
- **Browser:** http://localhost:3000
- **Mobile (same network):** http://[your-computer-ip]:3000

### Production
Deploy the contents of the `dist/` folder to any hosting service:
- Vercel
- Netlify
- GitHub Pages
- Any web hosting provider

---

## 📚 Resources

- **Vite Official Docs:** https://vitejs.dev/
- **Node.js Official:** https://nodejs.org/
- **npm Documentation:** https://docs.npmjs.com/

---

## ✨ Benefits of Using Vite

✅ **Fast Updates** - Changes appear instantly  
✅ **Better Performance** - Optimized production builds  
✅ **Modern Development** - ES modules support  
✅ **Easy Configuration** - Simple setup  
✅ **Production Ready** - Professional build pipeline  

---

Enjoy developing with Vite! 🚀
