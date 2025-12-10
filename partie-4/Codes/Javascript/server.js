const express = require('express');
const path = require('path')
const dotenv = require('dotenv');
const session = require('express-session');



dotenv.config();

const app = express();
const PORT = 2700;


const authRoutes = require("./routes/authRoutes");
const eventRoutes = require("./routes/eventRoutes");
const dashboardRoutes = require("./routes/dashboardRoutes");

const bodyParser = require('body-parser');
app.use(bodyParser.json({limit: '50mb'}));
app.use(bodyParser.urlencoded({limit: '50mb', extended: true}));

app.use(express.static(path.join(__dirname, 'public')));
app.use(express.urlencoded({ extended: true }));

app.use(session({
    secret: process.env.SESSION_SECRET,
    resave: false,
    saveUninitialized: false,
    cookie: {
        maxAge: 1000 * 60 * 60 * 24 * 30
    }
}));

app.set('view engine', 'ejs');
app.set('views', path.join(__dirname, 'views'));

app.get('/', (req, res) => {
    if(req.session.user) return res.redirect('/dashboard');
    return res.sendFile(path.join(__dirname, 'public', 'homepage/homepage.html'));
  });
  
app.use('/', authRoutes);
app.use('/', eventRoutes);
app.use('/', dashboardRoutes);

app.use((req, res, next) => {
    res.status(404).render('error', { message: "La page demandée est introuvable." });
});


app.listen(PORT, () => {
    console.log(`Serveur démarré sur le port ${PORT}`);
});