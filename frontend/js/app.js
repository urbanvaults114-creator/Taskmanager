// Agar file seedha khuli ho (file://) to bhi server se connect ho jaye
const BASE = location.protocol === 'file:' ? 'http://localhost:3000' : '';
const API = BASE + '/api';
const PRIORITY = { 1: 'High', 2: 'Medium', 3: 'Low' };
const $ = id => document.getElementById(id);

function toast(message, isError = false) {
  const t = $('toast');
  t.textContent = message;
  t.className = 'toast show' + (isError ? ' error' : '');
  setTimeout(() => (t.className = 'toast'), 2400);
}

function escapeHtml(s) {
  return s.replace(/[&<>"']/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' }[c]));
}

function showOffline(show) {
  $('offline').style.display = show ? 'block' : 'none';
}

async function request(url, options = {}) {
  try {
    const res = await fetch(url, options);
    showOffline(false);
    const data = await res.json();
    if (!res.ok) throw new Error(data.message || 'Request failed');
    return data;
  } catch (err) {
    if (err instanceof TypeError) {
      showOffline(true);
      toast('Server se connection nahi hua', true);
    } else {
      toast(err.message || 'Request failed', true);
    }
    throw err;
  }
}

async function loadTasks() {
  const tasks = await request(`${API}/tasks`);
  render(tasks);
}

function render(tasks) {
  const done = tasks.filter(t => t.completed).length;
  $('statTotal').textContent = tasks.length;
  $('statDone').textContent = done;
  $('statPending').textContent = tasks.length - done;

  if (!tasks.length) {
    $('list').innerHTML = '<div class="empty">Koi task nahi hai. Left side se naya task add karein.</div>';
    return;
  }
  $('list').innerHTML = tasks.map((t, i) => `
    <div class="task p${t.priority} ${t.completed ? 'done' : ''}">
      <div class="node">#${i + 1}</div>
      <div class="info">
        <h3>${escapeHtml(t.title)}</h3>
        ${t.description ? `<p>${escapeHtml(t.description)}</p>` : ''}
        <div class="meta">
          <span class="badge p${t.priority}">${PRIORITY[t.priority]}</span>
          <span class="badge status">ID ${t.id}</span>
          <span class="badge status">${t.completed ? '✔ Completed' : '⏳ Pending'}</span>
        </div>
      </div>
      <div class="actions">
        ${t.completed ? '' : `<button class="btn sm" onclick="completeTask(${t.id})">✔ Done</button>`}
        <button class="btn sm danger" onclick="deleteTask(${t.id})">🗑</button>
      </div>
    </div>`).join('');
}

$('taskForm').addEventListener('submit', async e => {
  e.preventDefault();
  const body = new URLSearchParams({
    title: $('title').value.trim(),
    description: $('description').value.trim(),
    priority: $('priority').value,
    position: $('position').value
  });
  await request(`${API}/tasks`, { method: 'POST', body });
  toast($('position').value ? 'Task inserted' : 'Task added');
  $('taskForm').reset();
  loadTasks();
});

async function deleteTask(id) {
  await request(`${API}/tasks/${id}`, { method: 'DELETE' });
  toast('Task deleted');
  loadTasks();
}

async function completeTask(id) {
  await request(`${API}/tasks/${id}/complete`, { method: 'PUT' });
  toast('Task completed');
  loadTasks();
}

$('btnSearch').addEventListener('click', async () => {
  const id = $('searchId').value;
  const box = $('searchResult');
  if (!id) return (box.innerHTML = '');
  try {
    const t = await request(`${API}/tasks/${id}`);
    box.innerHTML = `<div class="found"><b>${escapeHtml(t.title)}</b><br>
      ${escapeHtml(t.description || 'No description')}<br>
      Priority: ${PRIORITY[t.priority]} &middot; ${t.completed ? 'Completed' : 'Pending'}</div>`;
  } catch {
    box.innerHTML = '<div class="nf">Is ID ka task nahi mila.</div>';
  }
});

$('btnReverse').addEventListener('click', async () => {
  await request(`${API}/reverse`, { method: 'POST' });
  toast('List reversed');
  loadTasks();
});
$('btnSave').addEventListener('click', async () => {
  const r = await request(`${API}/save`, { method: 'POST' });
  toast(r.message);
});
$('btnLoad').addEventListener('click', async () => {
  const r = await request(`${API}/load`, { method: 'POST' });
  toast(r.message);
  loadTasks();
});

loadTasks().catch(() => {});
