const express = require('express');
const mongoose = require('mongoose');

const app = express();
app.use(express.json());

// MongoDB se connect
mongoose
  .connect('mongodb://localhost:27017/studentDB')
  .then(() => console.log('MongoDB connected'))
  .catch((err) => console.log('MongoDB error:', err.message));

// Student ka schema aur model
const studentSchema = new mongoose.Schema({
  name: String,
  age: Number,
  course: String,
});
const Student = mongoose.model('Student', studentSchema, 'students');

// JSON API
app.get('/api/students', async (req, res) => {
  const students = await Student.find().lean();
  res.json(students);
});

// Attractive student dashboard
app.get(['/students', '/'], async (req, res) => {
  const students = await Student.find().lean();
  const safe = (value = '') => String(value).replace(/[&<>"']/g, (char) => ({
    '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;'
  }[char]));
  const nameOf = (student) => student.student_name || student.name || 'Student';
  const average = students.length
    ? Math.round(students.reduce((sum, student) => sum + Number(student.marks || 0), 0) / students.length)
    : 0;
  const rows = students.map((student) => `
    <tr>
      <td><span class="avatar">${safe(nameOf(student).charAt(0).toUpperCase())}</span><strong>${safe(nameOf(student))}</strong></td>
      <td>${safe(student.course || '-')}</td>
      <td>${safe(student.city || '-')}</td>
      <td><span class="badge">${safe(student.grade || '-')}</span></td>
      <td><div class="score"><span>${safe(student.marks || 0)}%</span><div><i style="width:${Math.min(Number(student.marks || 0), 100)}%"></i></div></div></td>
    </tr>`).join('');

  res.send(`<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>StudentHub Dashboard</title>
<style>
@import url('https://fonts.googleapis.com/css2?family=DM+Sans:wght@400;500;600;700&family=Space+Grotesk:wght@600;700&display=swap');
:root{--ink:#17233c;--muted:#72809a;--purple:#6956e8;--bg:#f6f7fb;--card:#fff}*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--ink);font-family:'DM Sans',sans-serif}.wrap{max-width:1180px;margin:auto;padding:34px 24px 50px}.hero{background:linear-gradient(120deg,#222c58,#6956e8 70%,#8d73f0);color:white;border-radius:24px;padding:32px 36px;display:flex;justify-content:space-between;align-items:center;box-shadow:0 18px 38px #6956e82b}.hero h1{font:700 34px 'Space Grotesk';margin:0 0 8px}.hero p{margin:0;color:#dfe2ff}.logo{font-size:50px;filter:drop-shadow(0 6px 5px #0003)}.stats{display:grid;grid-template-columns:repeat(3,1fr);gap:18px;margin:22px 0}.stat,.panel{background:var(--card);border:1px solid #e9ebf3;border-radius:18px;box-shadow:0 8px 24px #27345b0b}.stat{padding:20px 22px}.stat small{color:var(--muted);font-weight:600}.stat b{display:block;font:700 30px 'Space Grotesk';margin-top:7px}.panel{padding:22px}.toolbar{display:flex;justify-content:space-between;align-items:center;margin-bottom:18px;gap:15px}.toolbar h2{font:700 21px 'Space Grotesk';margin:0}.search{border:1px solid #dfe3ef;border-radius:10px;padding:11px 14px;font:inherit;min-width:240px;outline:none}.search:focus{border-color:var(--purple);box-shadow:0 0 0 3px #6956e822}table{width:100%;border-collapse:collapse}th{text-align:left;color:var(--muted);font-size:12px;text-transform:uppercase;letter-spacing:.08em;padding:13px 12px;border-bottom:1px solid #edf0f6}td{padding:15px 12px;border-bottom:1px solid #f0f1f6}tr:hover{background:#fafaff}.avatar{display:inline-grid;place-items:center;width:34px;height:34px;border-radius:50%;background:#ece9ff;color:var(--purple);margin-right:10px;font-weight:700}.badge{background:#e9f8ef;color:#16804a;border-radius:20px;padding:5px 11px;font-weight:700;font-size:12px}.score{display:flex;align-items:center;gap:10px}.score>span{width:35px;font-weight:700}.score div{width:70px;height:7px;background:#edf0f6;border-radius:9px;overflow:hidden}.score i{display:block;height:100%;background:linear-gradient(90deg,#ffb85c,#6956e8);border-radius:9px}@media(max-width:700px){.wrap{padding:18px 12px}.hero{padding:24px;}.hero h1{font-size:27px}.logo{font-size:36px}.stats{grid-template-columns:1fr}.toolbar{align-items:stretch;flex-direction:column}.search{min-width:0;width:100%}.panel{overflow:auto}table{min-width:650px}}
</style></head><body><main class="wrap"><section class="hero"><div><h1>StudentHub</h1><p>Manage and explore your student performance</p></div><div class="logo">🎓</div></section>
<section class="stats"><div class="stat"><small>Total Students</small><b>${students.length}</b></div><div class="stat"><small>Average Marks</small><b>${average}%</b></div><div class="stat"><small>Database</small><b>MongoDB</b></div></section>
<section class="panel"><div class="toolbar"><h2>Student Directory</h2><input class="search" id="search" placeholder="Search students, course or city..." oninput="filterRows()"></div><table><thead><tr><th>Student</th><th>Course</th><th>City</th><th>Grade</th><th>Marks</th></tr></thead><tbody id="rows">${rows}</tbody></table></section></main>
<script>function filterRows(){const q=document.getElementById('search').value.toLowerCase();document.querySelectorAll('#rows tr').forEach(row=>row.style.display=row.innerText.toLowerCase().includes(q)?'':'none')}</script></body></html>`);
});

// Ek student dekho
app.get('/students/:id', async (req, res) => {
  try {
    const student = await Student.findById(req.params.id);
    if (!student) return res.status(404).json({ message: 'Student not found' });
    res.json(student);
  } catch (err) {
    res.status(400).json({ message: 'Invalid id' });
  }
});

// Naya student add karo
app.post('/students', async (req, res) => {
  const student = await Student.create(req.body);
  res.status(201).json(student);
});

// Student update karo
app.put('/students/:id', async (req, res) => {
  try {
    const student = await Student.findByIdAndUpdate(req.params.id, req.body, { new: true });
    if (!student) return res.status(404).json({ message: 'Student not found' });
    res.json(student);
  } catch (err) {
    res.status(400).json({ message: 'Invalid id' });
  }
});

// Student delete karo
app.delete('/students/:id', async (req, res) => {
  try {
    const student = await Student.findByIdAndDelete(req.params.id);
    if (!student) return res.status(404).json({ message: 'Student not found' });
    res.json({ message: 'Student deleted', student });
  } catch (err) {
    res.status(400).json({ message: 'Invalid id' });
  }
});

app.listen(5000, () => console.log('Server running on http://localhost:5000'));
