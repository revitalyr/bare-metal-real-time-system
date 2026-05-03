/**
 * MermaidHeightAdjuster - Utility for scaling and height adjustment of Mermaid diagrams
 * 
 * Features:
 * - Tab switching with diagram rendering
 * - Scale controls (zoom in/out/reset)
 * - Diagram container auto-sizing based on SVG BBox
 * - Sticky scale controls (position: sticky)
 */

class MermaidHeightAdjuster {
    constructor() {
        this.currentScale = 100;
        this.minScale = 50;
        this.maxScale = 200;
        this.scaleStep = 10;
        
        this.init();
    }
    
    init() {
        this.setupTabSwitching();
        this.setupScaleControls();
        this.initializeMermaid();
    }
    
    async initializeMermaid() {
        await mermaid.initialize({
            startOnLoad: false,
            theme: 'default',
            themeVariables: {
                primaryColor: '#667eea',
                primaryTextColor: '#333',
                lineColor: '#667eea',
                secondaryColor: '#764ba2',
                fontSize: '14px'
            },
            flowchart: { useMaxWidth: false, htmlLabels: true }
        });
        
        // Render first tab diagram
        this.renderActiveTab();
    }
    
    setupTabSwitching() {
        const tabs = document.querySelectorAll('.nav-tab');
        
        tabs.forEach(tab => {
            tab.addEventListener('click', () => {
                const tabId = tab.getAttribute('data-tab');
                if (!tabId) return;
                
                // Update tab active state
                tabs.forEach(t => t.classList.remove('active'));
                tab.classList.add('active');
                
                // Update content visibility
                document.querySelectorAll('.tab-content').forEach(content => {
                    content.classList.remove('active');
                });
                const activeContent = document.getElementById(tabId);
                if (!activeContent) return;
                activeContent.classList.add('active');
                
                // Render diagrams in the active tab
                setTimeout(() => {
                    this.renderDiagramsInTab(activeContent);
                }, 100);
            });
        });
    }
    
    renderActiveTab() {
        const activeContent = document.querySelector('.tab-content.active');
        if (activeContent) {
            setTimeout(() => {
                this.renderDiagramsInTab(activeContent);
            }, 100);
        }
    }
    
    async renderDiagramsInTab(container) {
        const diagrams = container.querySelectorAll('.mermaid');
        
        for (const diagram of diagrams) {
            // Skip already rendered diagrams (contain SVG)
            if (diagram.querySelector('svg')) continue;
            
            // Get original mermaid text from data attribute or textContent
            let mermaidText = diagram.getAttribute('data-original');
            if (!mermaidText) {
                mermaidText = diagram.textContent;
                diagram.setAttribute('data-original', mermaidText);
            }
            
            const id = 'mermaid-' + Math.random().toString(36).substr(2, 9);
            
            try {
                const { svg } = await mermaid.render(id, mermaidText);
                diagram.innerHTML = svg;
                
                // Adjust container after rendering
                const diagramContainer = diagram.closest('.diagram-container');
                if (diagramContainer) {
                    this.adjustDiagram(diagramContainer);
                    this.applyCurrentScale(diagramContainer);
                }
            } catch (error) {
                console.error('Mermaid render error:', error);
                diagram.innerHTML = '<div style="color: #dc3545; padding: 20px; text-align: center;">⚠️ Diagram render failed. Check console for details.</div>';
            }
        }
    }
    
    setupScaleControls() {
        document.addEventListener('click', (e) => {
            if (e.target.hasAttribute('data-scale-delta')) {
                const delta = parseInt(e.target.getAttribute('data-scale-delta'), 10);
                this.changeScale(delta, e.target.closest('.diagram-container'));
            }
            
            if (e.target.hasAttribute('data-reset-scale')) {
                this.resetScale(e.target.closest('.diagram-container'));
            }
        });
    }
    
    changeScale(delta, container) {
        const newScale = this.currentScale + delta;
        
        if (newScale >= this.minScale && newScale <= this.maxScale) {
            this.currentScale = newScale;
            this.updateScaleDisplay(container);
            this.applyCurrentScale(container);
        }
    }
    
    resetScale(container) {
        this.currentScale = 100;
        this.updateScaleDisplay(container);
        this.applyCurrentScale(container);
    }
    
    updateScaleDisplay(container) {
        if (!container) {
            // Update all scale displays
            document.querySelectorAll('.scale-display').forEach(display => {
                display.textContent = this.currentScale + '%';
            });
        } else {
            const display = container.querySelector('.scale-display');
            if (display) {
                display.textContent = this.currentScale + '%';
            }
        }
    }
    
    applyCurrentScale(container) {
        if (!container) return;
        
        const wrapper = container.querySelector('.diagram-wrapper');
        if (wrapper) {
            wrapper.style.transform = `scale(${this.currentScale / 100})`;
        }
    }
    
    adjustDiagram(container) {
        if (!container) return;
        
        const svg = container.querySelector('svg');
        if (!svg) return;
        
        // Get SVG bounding box
        const bbox = svg.getBBox ? svg.getBBox() : { width: 0, height: 0 };
        
        // Calculate scaled dimensions
        const scale = this.currentScale / 100;
        const scaledWidth = bbox.width * scale;
        const scaledHeight = bbox.height * scale;
        
        // Update container minimum dimensions to accommodate scaled SVG
        const minWidth = Math.max(400, scaledWidth + 40);
        const minHeight = Math.max(300, scaledHeight + 40);
        
        container.style.minWidth = minWidth + 'px';
        container.style.minHeight = minHeight + 'px';
        
        // Ensure SVG has proper dimensions
        if (!svg.getAttribute('width')) {
            svg.setAttribute('width', bbox.width);
        }
        if (!svg.getAttribute('height')) {
            svg.setAttribute('height', bbox.height);
        }
    }
}

// Auto-initialize when DOM is ready
if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', () => {
        if (!window.mermaidAdjuster) {
            window.mermaidAdjuster = new MermaidHeightAdjuster();
        }
    });
} else {
    if (!window.mermaidAdjuster) {
        window.mermaidAdjuster = new MermaidHeightAdjuster();
    }
}
