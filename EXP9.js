// REST API for managing students with Express and MongoDB.
const express = require('express');
const mongoose = require('mongoose');

const app = express();
const PORT = 5000;
const MONGODB_URI = 'mongodb://127.0.0.1:27017/studentDB';

app.use(express.json());

const studentSchema = new mongoose.Schema(
  {
    roll_no: { type: Number, min: 1 },
    student_name: { type: String, required: true, trim: true },
    age: { type: Number, min: 1 },
    gender: { type: String, trim: true },
    course: { type: String, trim: true },
    section: { type: String, trim: true },
    attendance_percent: { type: Number, min: 0, max: 100 },
    marks: { type: Number, min: 0, max: 100 },
    grade: { type: String, trim: true },
    city: { type: String, trim: true },
  }
);

const Student = mongoose.model('Student', studentSchema, 'students');

// Root route - an attractive dashboard for the student REST API.
app.get('/', (req, res) => {
  res.type('html').send(`<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>StudentHub | Student Directory</title>
  <style>
    @import url('https://fonts.googleapis.com/css2?family=DM+Sans:wght@400;500;600;700&family=Manrope:wght@500;600;700;800&display=swap');
    :root{--ink:#19253b;--muted:#7d899f;--line:#e8ecf3;--purple:#6557e8;--mint:#19b88a;--paper:#fff;--bg:#f4f6fb}
    *{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--ink);font-family:'DM Sans',sans-serif}button,input,select{font:inherit}.shell{max-width:1440px;margin:auto;padding:24px 34px 44px}
    .topbar{display:flex;align-items:center;justify-content:space-between;margin-bottom:24px}.brand{display:flex;align-items:center;gap:10px;color:var(--ink);font:800 20px Manrope,sans-serif;text-decoration:none;letter-spacing:-.6px}.brand b{color:var(--purple)}.brandIcon{display:grid;place-items:center;width:36px;height:36px;border-radius:12px;background:var(--purple);color:white;font-size:21px;box-shadow:0 7px 15px #6557e83b}.connection{display:flex;align-items:center;gap:9px;border:1px solid var(--line);border-radius:30px;background:#fff;padding:9px 14px;color:#63708a;font-size:12px;font-weight:700}.connection i{width:8px;height:8px;border-radius:50%;background:#19b88a;box-shadow:0 0 0 4px #19b88a1e}
    .hero{position:relative;overflow:hidden;display:flex;align-items:center;justify-content:space-between;min-height:270px;padding:36px 44px;border-radius:24px;background:linear-gradient(112deg,#222b55,#514cbd 60%,#7865ee);color:#fff;box-shadow:0 18px 38px #393b7a24}.hero:after{content:"";position:absolute;width:430px;height:430px;border:1px solid #ffffff1c;border-radius:50%;right:9%;top:-220px;box-shadow:0 0 0 38px #ffffff09,0 0 0 78px #ffffff07}.eyebrow{margin:0 0 13px;color:#c9c9ff;font-size:11px;font-weight:700;letter-spacing:2px}.hero h1{margin:0;font:800 clamp(32px,4vw,47px)/1.08 Manrope,sans-serif;letter-spacing:-1.7px}.hero h1 em{color:#c9c3ff;font-style:normal}.hero p.sub{max-width:520px;margin:14px 0 22px;color:#e2e3ff;font-size:14px;line-height:1.65}.heroActions{display:flex;gap:11px;align-items:center}.primaryLight,.apiLink{border:0;border-radius:10px;padding:11px 16px;text-decoration:none;font-weight:700;font-size:12px;cursor:pointer}.primaryLight{background:white;color:#5146c7}.apiLink{color:#eeeaff;border:1px solid #ffffff46}.heroArt{z-index:1;display:grid;place-items:center;width:190px;height:190px;margin-right:9%;border:1px solid #ffffff43;border-radius:50%;background:#ffffff10;font-size:78px;box-shadow:0 0 0 18px #ffffff0b,0 0 0 38px #ffffff08;transform:rotate(-8deg)}
    .stats{display:grid;grid-template-columns:repeat(3,1fr);gap:16px;margin:19px 0}.stat{position:relative;overflow:hidden;padding:18px 20px;border:1px solid var(--line);border-radius:16px;background:var(--paper);box-shadow:0 8px 24px #27345b08}.stat label{display:block;color:var(--muted);font-size:10px;font-weight:700;letter-spacing:1.1px}.stat strong{display:block;margin-top:7px;font:800 27px Manrope,sans-serif;letter-spacing:-1px}.stat .accent{position:absolute;right:19px;top:22px;display:grid;place-items:center;width:38px;height:38px;border-radius:12px;background:#f0eeff;color:var(--purple);font-size:17px}.stat:nth-child(2) .accent{background:#e8faf4;color:#159d75}.stat:nth-child(3) .accent{background:#fff3e6;color:#e99536}.stat small{color:var(--muted);font-size:11px}
    .layout{display:grid;grid-template-columns:minmax(0,1.55fr) minmax(315px,.8fr);gap:18px;align-items:start}.panel{min-width:0;border:1px solid var(--line);border-radius:17px;background:var(--paper);box-shadow:0 8px 24px #27345b08}.directory{padding:21px 0 5px}.panelHead{display:flex;align-items:center;justify-content:space-between;gap:14px;padding:0 21px 18px}.panelHead h2,.formHead h2{margin:0;font:800 18px Manrope,sans-serif;letter-spacing:-.4px}.panelHead p,.formHead p{margin:5px 0 0;color:var(--muted);font-size:12px}.search{width:min(255px,45%);border:1px solid var(--line);border-radius:10px;padding:10px 12px;outline:none;color:var(--ink);background:#fbfcff;font-size:12px}.search:focus,.field input:focus,.field select:focus{border-color:#9389f1;box-shadow:0 0 0 3px #6557e817}.tableWrap{overflow:auto}table{width:100%;min-width:650px;border-collapse:collapse}th{padding:11px 13px;background:#fafbfe;border-top:1px solid #f0f2f7;border-bottom:1px solid #edf0f6;text-align:left;color:#8994a7;font-size:9px;letter-spacing:1px;text-transform:uppercase}td{padding:13px;border-bottom:1px solid #f0f2f7;color:#526078;font-size:12px}tbody tr:hover{background:#fbfaff}.person{display:flex;align-items:center;gap:9px;color:var(--ink);font-weight:700;white-space:nowrap}.avatar{display:grid;place-items:center;width:31px;height:31px;border-radius:10px;background:#eeecff;color:var(--purple);font-weight:800}.grade{display:inline-block;min-width:34px;padding:4px 7px;border-radius:20px;background:#e9f8f2;color:#13805f;text-align:center;font-size:10px;font-weight:800}.score{font-weight:700;color:#313e56}.actions{display:flex;gap:6px}.iconBtn{border:1px solid var(--line);border-radius:7px;padding:5px 8px;background:#fff;color:#66738a;cursor:pointer;font-size:11px}.iconBtn:hover{border-color:#c8c2ff;color:var(--purple)}.iconBtn.delete:hover{border-color:#ffc9c5;color:#db554d}.empty{display:none;padding:35px 12px;text-align:center;color:var(--muted);font-size:13px}
    .formPanel{padding:21px}.formHead{margin-bottom:18px}.fields{display:grid;grid-template-columns:1fr 1fr;gap:12px}.field{display:flex;flex-direction:column;gap:6px}.field.wide{grid-column:1/-1}.field label{color:#78849a;font-size:10px;font-weight:700;letter-spacing:.4px}.field input,.field select{width:100%;min-width:0;border:1px solid var(--line);border-radius:9px;padding:10px 11px;outline:none;background:#fcfdff;color:var(--ink);font-size:12px}.formButtons{display:flex;gap:8px;margin-top:17px}.saveBtn,.cancelBtn{border:0;border-radius:9px;padding:11px 14px;font-size:12px;font-weight:700;cursor:pointer}.saveBtn{flex:1;background:var(--purple);color:white;box-shadow:0 7px 15px #6557e82e}.saveBtn:hover{background:#5145d1}.cancelBtn{display:none;border:1px solid var(--line);background:white;color:#66738a}.notice{min-height:18px;margin-top:11px;color:#c24c45;font-size:11px}.apiNote{margin-top:14px;padding:11px 12px;border-radius:10px;background:#f7f7fc;color:#78849a;font-size:10px;line-height:1.7}.apiNote code{color:#5146c7;font-weight:700}.footer{display:flex;justify-content:space-between;gap:12px;margin-top:20px;color:#8b96a8;font-size:10px}.footer code{color:#6c62d6}
    @media(max-width:900px){.shell{padding:18px}.layout{grid-template-columns:1fr}.formPanel{order:-1}.heroArt{margin-right:4%}}@media(max-width:600px){.shell{padding:13px}.hero{min-height:260px;padding:26px 22px}.heroArt{position:absolute;right:-35px;bottom:-23px;width:120px;height:120px;font-size:48px;opacity:.6}.heroActions{flex-wrap:wrap}.stats{gap:9px}.stat{padding:14px}.stat .accent{display:none}.stat strong{font-size:22px}.panelHead{align-items:flex-start;flex-direction:column}.search{width:100%}.fields{gap:10px}.connection{font-size:10px;padding:8px 10px}.footer{flex-direction:column}}
  </style>
</head>
<body>
  <main class="shell">
    <header class="topbar"><a class="brand" href="/"><span class="brandIcon">✦</span>Student<b>Hub</b></a><div class="connection"><i></i> MongoDB connected</div></header>
    <section class="hero"><div><p class="eyebrow">STUDENT MANAGEMENT</p><h1>Every student,<br><em>one clear view.</em></h1><p class="sub">A simple space to manage your student directory, track performance, and keep every detail close at hand.</p><div class="heroActions"><button class="primaryLight" onclick="document.getElementById('studentName').focus();document.getElementById('studentFormPanel').scrollIntoView({behavior:'smooth'})">＋ Add a student</button><a class="apiLink" href="/students" target="_blank">View JSON API ↗</a></div></div><div class="heroArt" aria-hidden="true">🎓</div></section>
    <section class="stats"><article class="stat"><label>TOTAL STUDENTS</label><strong id="totalStudents">—</strong><small>In your directory</small><span class="accent">♧</span></article><article class="stat"><label>AVERAGE MARKS</label><strong id="averageMarks">—</strong><small>Across all students</small><span class="accent">↗</span></article><article class="stat"><label>TOP PERFORMER</label><strong id="topPerformer" style="font-size:18px">—</strong><small id="topMarks">Best marks</small><span class="accent">★</span></article></section>
    <section class="layout">
      <article class="panel directory"><div class="panelHead"><div><h2>Student directory</h2><p id="shownCount">Loading students…</p></div><input class="search" id="search" type="search" placeholder="⌕  Search by name, course, or city"></div><div class="tableWrap"><table><thead><tr><th>Student</th><th>Course</th><th>City</th><th>Marks</th><th>Grade</th><th>Actions</th></tr></thead><tbody id="studentRows"></tbody></table></div><div class="empty" id="emptyState">No students match your search.</div></article>
      <aside class="panel formPanel" id="studentFormPanel"><div class="formHead"><h2 id="formTitle">Add a student</h2><p>Fill in the details to add to your directory.</p></div><form id="studentForm"><div class="fields">
        <div class="field wide"><label for="studentName">STUDENT NAME *</label><input id="studentName" name="student_name" required placeholder="e.g. Aanya Sharma"></div>
        <div class="field"><label for="rollNo">ROLL NUMBER</label><input id="rollNo" name="roll_no" type="number" min="1" placeholder="e.g. 21"></div>
        <div class="field"><label for="age">AGE</label><input id="age" name="age" type="number" min="1" placeholder="e.g. 20"></div>
        <div class="field"><label for="course">COURSE</label><input id="course" name="course" placeholder="e.g. CSE"></div>
        <div class="field"><label for="section">SECTION</label><input id="section" name="section" placeholder="e.g. A"></div>
        <div class="field"><label for="city">CITY</label><input id="city" name="city" placeholder="e.g. Delhi"></div>
        <div class="field"><label for="gender">GENDER</label><input id="gender" name="gender" placeholder="Optional"></div>
        <div class="field"><label for="marks">MARKS</label><input id="marks" name="marks" type="number" min="0" max="100" placeholder="0–100"></div>
        <div class="field"><label for="grade">GRADE</label><input id="grade" name="grade" placeholder="e.g. A"></div>
        <div class="field wide"><label for="attendance">ATTENDANCE (%)</label><input id="attendance" name="attendance_percent" type="number" min="0" max="100" placeholder="0–100"></div>
      </div><div class="formButtons"><button class="saveBtn" id="submitButton" type="submit">＋ Add student</button><button class="cancelBtn" id="cancelEdit" type="button">Cancel</button></div><div class="notice" id="notice" role="status"></div></form><div class="apiNote">Powered by Express + MongoDB<br><code>POST</code> add · <code>PUT</code> edit · <code>DELETE</code> remove</div></aside>
    </section>
    <footer class="footer"><span>StudentHub · Student directory</span><span>REST API: <code>GET /students</code> · <code>POST /students</code> · <code>PUT /students/:id</code> · <code>DELETE /students/:id</code></span></footer>
  </main>
  <script>
    var students = [];
    var editingId = null;
    var form = document.getElementById('studentForm');
    var rows = document.getElementById('studentRows');
    var notice = document.getElementById('notice');
    var numericFields = ['roll_no', 'age', 'attendance_percent', 'marks'];
    function safe(value) { return String(value == null ? '' : value).replace(/[&<>"']/g, function (c) { return {'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]; }); }
    function render() {
      var query = document.getElementById('search').value.trim().toLowerCase();
      var filtered = students.filter(function (s) { return [s.student_name,s.course,s.city,s.grade].join(' ').toLowerCase().includes(query); });
      rows.innerHTML = filtered.map(function (s) {
        var name = s.student_name || 'Student';
        return '<tr><td><div class="person"><span class="avatar">' + safe(name.charAt(0).toUpperCase()) + '</span>' + safe(name) + '</div></td>' +
          '<td>' + safe(s.course || '—') + '</td><td>' + safe(s.city || '—') + '</td><td class="score">' + safe(s.marks == null ? '—' : s.marks + '%') + '</td>' +
          '<td><span class="grade">' + safe(s.grade || '—') + '</span></td><td><div class="actions"><button class="iconBtn" data-action="edit" data-id="' + safe(s._id) + '" title="Edit student">Edit</button><button class="iconBtn delete" data-action="delete" data-id="' + safe(s._id) + '" title="Delete student">Delete</button></div></td></tr>';
      }).join('');
      document.getElementById('emptyState').style.display = filtered.length ? 'none' : 'block';
      document.getElementById('totalStudents').textContent = students.length;
      document.getElementById('shownCount').textContent = query ? filtered.length + ' of ' + students.length + ' students' : students.length + ' students in your directory';
      var avg = students.length ? Math.round(students.reduce(function (sum, s) { return sum + Number(s.marks || 0); }, 0) / students.length) : 0;
      document.getElementById('averageMarks').textContent = avg + '%';
      var top = students.reduce(function (best, s) { return Number(s.marks || 0) > Number(best && best.marks || 0) ? s : best; }, null);
      document.getElementById('topPerformer').textContent = top ? (top.student_name || 'Student') : '—';
      document.getElementById('topMarks').textContent = top ? (top.marks || 0) + '% marks' : 'No records yet';
    }
    async function loadStudents() {
      try {
        var response = await fetch('/students');
        if (!response.ok) throw new Error('Could not load students.');
        students = await response.json(); render();
      } catch (error) { notice.textContent = error.message; }
    }
    function resetForm() {
      editingId = null; form.reset();
      document.getElementById('formTitle').textContent = 'Add a student';
      document.getElementById('submitButton').textContent = '＋ Add student';
      document.getElementById('cancelEdit').style.display = 'none';
    }
    document.getElementById('search').addEventListener('input', render);
    document.getElementById('cancelEdit').addEventListener('click', function () { resetForm(); notice.textContent = ''; });
    rows.addEventListener('click', async function (event) {
      var button = event.target.closest('button[data-action]'); if (!button) return;
      var student = students.find(function (s) { return s._id === button.dataset.id; }); if (!student) return;
      if (button.dataset.action === 'edit') {
        editingId = student._id;
        ['student_name','roll_no','age','course','section','city','gender','marks','grade','attendance_percent'].forEach(function (key) {
          var field = form.elements.namedItem(key); if (field) field.value = student[key] == null ? '' : student[key];
        });
        document.getElementById('formTitle').textContent = 'Edit student';
        document.getElementById('submitButton').textContent = 'Save changes';
        document.getElementById('cancelEdit').style.display = 'block';
        document.getElementById('studentFormPanel').scrollIntoView({behavior:'smooth',block:'center'});
      } else if (window.confirm('Delete ' + (student.student_name || 'this student') + '?')) {
        try {
          var response = await fetch('/students/' + encodeURIComponent(student._id), {method:'DELETE'});
          var result = await response.json(); if (!response.ok) throw new Error(result.message || 'Delete failed.');
          notice.textContent = 'Student deleted successfully.'; await loadStudents();
        } catch (error) { notice.textContent = error.message; }
      }
    });
    form.addEventListener('submit', async function (event) {
      event.preventDefault(); notice.textContent = '';
      var payload = {};
      new FormData(form).forEach(function (value, key) {
        var clean = String(value).trim(); if (!clean) return;
        payload[key] = numericFields.includes(key) ? Number(clean) : clean;
      });
      try {
        var response = await fetch(editingId ? '/students/' + encodeURIComponent(editingId) : '/students', {
          method: editingId ? 'PUT' : 'POST', headers:{'Content-Type':'application/json'}, body:JSON.stringify(payload)
        });
        var result = await response.json(); if (!response.ok) throw new Error(result.message || 'Request failed.');
        notice.textContent = editingId ? 'Student updated successfully.' : 'Student added successfully.';
        resetForm(); await loadStudents();
      } catch (error) { notice.textContent = error.message; }
    });
    loadStudents();
  </script>
</body>
</html>`);
});

// GET /students - retrieve all students.
app.get('/students', async (req, res) => {
  try {
    const students = await Student.find().sort({ roll_no: 1 });
    res.json(students);
  } catch (error) {
    res.status(500).json({ message: 'Could not retrieve students.' });
  }
});

// POST /students - add a student.
app.post('/students', async (req, res) => {
  try {
    const student = await Student.create(req.body);
    res.status(201).json(student);
  } catch (error) {
    const status = error.name === 'ValidationError' || error.name === 'CastError' ? 400 : 500;
    res.status(status).json({ message: error.message });
  }
});

// PUT /students/:id - update a student by ID.
app.put('/students/:id', async (req, res) => {
  try {
    const student = await Student.findByIdAndUpdate(req.params.id, req.body, {
      new: true,
      runValidators: true,
    });

    if (!student) {
      return res.status(404).json({ message: 'Student not found.' });
    }

    res.json(student);
  } catch (error) {
    const status = error.name === 'CastError' || error.name === 'ValidationError' ? 400 : 500;
    res.status(status).json({ message: error.message });
  }
});

// DELETE /students/:id - delete a student by ID.
app.delete('/students/:id', async (req, res) => {
  try {
    const student = await Student.findByIdAndDelete(req.params.id);

    if (!student) {
      return res.status(404).json({ message: 'Student not found.' });
    }

    res.json({ message: 'Student deleted successfully.', student });
  } catch (error) {
    const status = error.name === 'CastError' ? 400 : 500;
    res.status(status).json({ message: error.message });
  }
});

mongoose
  .connect(MONGODB_URI)
  .then(() => {
    console.log('Connected to MongoDB.');
    app.listen(PORT, () => {
      console.log(`Server running at http://localhost:${PORT}`);
    });
  })
  .catch((error) => {
    console.error('MongoDB connection failed:', error.message);
    process.exitCode = 1;
  });
