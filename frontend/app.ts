// интерфейс данных от C++
interface SystemStats {
    cpu: { percent: number };
    memory: { total_mb: number; used_mb: number; percent: number };
}

interface Window {
    getSysStats: () => Promise<SystemStats>;
}

const cpuBar = document.getElementById('cpu-bar') as HTMLDivElement;
const cpuVal = document.getElementById('cpu-val') as HTMLSpanElement;

const memBar = document.getElementById('mem-bar') as HTMLDivElement;
const memVal = document.getElementById('mem-val') as HTMLSpanElement;

async function updateDashboard() {
    try {
        const stats = await window.getSysStats();

        // Обновление CPU
        cpuBar.style.width = `${stats.cpu.percent}%`;
        cpuVal.innerText = `${stats.cpu.percent.toFixed(1)}%`;

        // Обновление RAM
        memBar.style.width = `${stats.memory.percent}%`;
        memVal.innerText = `${stats.memory.used_mb} / ${stats.memory.total_mb} MB (${stats.memory.percent.toFixed(1)}%)`;
        
    } catch (error) {
        console.error("Ошибка IPC связи с C++:", error);
    }
}

setInterval(updateDashboard, 1000);
updateDashboard();