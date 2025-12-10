import CalendarLib from "../calendar-library.js";

import { convertToHourFormat, afficheDate } from '../date-utils.js';


let date = new Date();
let invitations = [];
let participations = [];

/**
 * Crée un carrousel pour afficher une liste de réunions
 * @param {Array} items - Liste des réunions à afficher
 * @param {string} containerId - ID du conteneur pour le carrousel
 * @param {string} carouselId - ID de base pour le carrousel
 * @param {boolean} withButtons - Inclure des boutons d'action (true/false)
 * @param {Function} acceptFunction - Fonction pour accepter une invitation
 * @param {Function} declineFunction - Fonction pour décliner une invitation
 */
function createReunionCarousel(items, containerId, carouselId, withButtons, acceptFunction, declineFunction, afficherDate) {
    $(`#${containerId}`).empty();

    if (!items || items.length === 0) {
        $(`#${containerId}`).append(`<p class="lead">Pas de réunion</p>`);
        return;
    }

    $(`#${containerId}`).append(`
        <div id="${carouselId}" class="carousel slide" data-bs-ride="carousel" data-bs-scroll="false">
            <div id="${carouselId}-indicators" class="carousel-indicators"></div>
            <div id="${carouselId}-inner" class="carousel-inner h-100"></div>
            <button class="carousel-control-prev" type="button" data-bs-target="#${carouselId}" data-bs-slide="prev" ${items.length <= 1 ? 'style="display: none;"' : ''}>
                <span class="carousel-control-prev-icon" aria-hidden="true" style="filter: invert(1);"></span>
            </button>
            <button class="carousel-control-next" type="button" data-bs-target="#${carouselId}" data-bs-slide="next" ${items.length <= 1 ? 'style="display: none;"' : ''}>
                <span class="carousel-control-next-icon" aria-hidden="true" style="filter: invert(1);"></span>
            </button>
        </div>
    `);

    for (let index = 0; index < items.length; index++) {
        let item = items[index];

        $(`#${carouselId}-indicators`).append(`
            <button type="button" data-bs-target="#${carouselId}" data-bs-slide-to="${index}" 
                ${index === 0 ? 'class="active"' : ''} style="filter: invert(1);" ${items.length <= 1 ? 'style="display: none;"' : ''}></button>
        `);

        let participantsId = `${carouselId}-participants-${index}`;

        // Ajouter simplement un indicateur de conflit au titre si nécessaire
        let conflictIndicator = item.hasConflict ? 
            `<i class="bi bi-exclamation-circle conflict-icon"></i>` : '';

        let itemHtml = `
            <div class="carousel-item h-100 ${index === 0 ? 'active' : ''}">
                <div class="d-flex align-items-center justify-content-center h-100">
                    <div class="p-5">
                        <h2>${conflictIndicator}${item.nom}</h2>

                        <div class="d-flex mb-3 mt-2 ms-1">
                            ${afficherDate ? `
                                <div class="me-3 d-flex align-items-center">
                                    <i class="bi bi-calendar3 me-2" style="color: #6f42c1;"></i>
                                    <span class="lead mb-0">${afficheDate(new Date(item.date))}</span>
                                </div>
                            ` : ''}
                            <div class="d-flex align-items-center">
                                <i class="bi bi-clock me-2" style="color: #6f42c1;"></i>
                                <span class="lead mb-0">
                                    ${convertToHourFormat(item.heure_debut)}
                                    - 
                                    ${convertToHourFormat(item.heure_fin)}
                                </span>
                            </div>
                        </div>

                        <p class="lead">${item.description}</p>
                        <p class="lead" id="${participantsId}"></p>`;


        let conflictBtnId = `conflict-btn-${item.id}`;                
        // Ajout des boutons
        if (withButtons) {
            // Ajouter un bouton de conflit seulement si nécessaire
            let conflictBtn = '';
            if (item.hasConflict) {
                
                conflictBtn = `
                    <button type="button" class="btn btn-conflict" id="${conflictBtnId}">
                        Voir le conflit
                    </button>
                `;
            }
            
            itemHtml += `
                <div class="d-flex justify-content-center gap-3 mt-4">
                    ${conflictBtn}
                    <button type="button" class="btn btn-success accept-btn" data-index="${index}" data-bs-scroll="false">Participer</button>
                    <button type="button" class="btn btn-danger decline-btn" data-index="${index}" data-bs-scroll="false">Décliner</button>
                </div>`;
        }

        itemHtml += `
                    </div>
                </div>
            </div>`;

        $(`#${carouselId}-inner`).append(itemHtml);

        if (!item.users || item.users.length === 0) {
            $(`#${participantsId}`).append(`<h3>Pas de participants</h3>`);
        } else {
            $(`#${participantsId}`).append(`<h3>Participants: </h3>`);
            
            for (let userIndex = 0; userIndex < item.users.length; userIndex++) {
                let user = item.users[userIndex];
                $(`#${participantsId}`).append(`${user.prenom} ${user.nom}${userIndex < item.users.length - 1 ? ', ' : ''}`);
            }
        }

        if (item.hasConflict) {
            $(`#${conflictBtnId}`).on('click', function() {
                showConflictDetails(item.id);
            });
        }
    }

    

    if (withButtons) {
        $(`#${containerId} .accept-btn`).click(function() {
            let index = $(this).data('index');
            acceptFunction(index);
        });

        $(`#${containerId} .decline-btn`).click(function() {
            let index = $(this).data('index');
            declineFunction(index);
        });
    }

    if (items.length <= 1) {
        $(`#${carouselId}-indicators`).hide();
    }
}

// Une fonction simple pour afficher les détails des conflits
function showConflictDetails(invitationId) {
    $.ajax({
        url: `/api/invitations/${invitationId}/conflicts`,
        type: "GET",
        success: function(data) {
            const conflicts = data.conflicts;
            
            // Créer un modal simple et optimisé pour mobile
            let modalContent = `
                <div class="modal-content">
                    <div class="modal-header">
                        <h5 class="modal-title">Conflit de calendrier</h5>
                        <button type="button" class="btn-close" data-bs-dismiss="modal" aria-label="Close"></button>
                    </div>
                    <div class="modal-body">`;
            
            if (conflicts.length === 0) {
                modalContent += '<p>Aucun conflit détecté.</p>';
            } else {
                modalContent += '<p>Cette réunion est en conflit avec:</p>';
                modalContent += '<ul class="list-group">';
                
                conflicts.forEach(conflict => {
                    const startDate = new Date(conflict.start);
                    
                    const formattedDate = startDate.toLocaleString('fr-FR', {
                        day: '2-digit',
                        month: '2-digit',
                        hour: '2-digit', 
                        minute: '2-digit'
                    });
                    
                    modalContent += `<li class="list-group-item">
                        ${conflict.title}<br>
                        <small>${formattedDate}</small>
                    </li>`;
                });
                
                modalContent += '</ul>';
            }
            
            modalContent += `
                    </div>
                    <div class="modal-footer">
                        <button type="button" class="btn btn-secondary" data-bs-dismiss="modal">Fermer</button>
                    </div>
                </div>`;
            
            // Créer le modal s'il n'existe pas
            if (!$('#conflictModal').length) {
                $('body').append(`
                    <div class="modal fade conflict-modal" id="conflictModal" tabindex="-1" aria-hidden="true">
                        <div class="modal-dialog modal-dialog-centered">
                        </div>
                    </div>
                `);
            }
            
            // Mettre à jour le contenu
            $('#conflictModal .modal-dialog').html(modalContent);
            
            // Afficher le modal
            const conflictModal = new bootstrap.Modal(document.getElementById('conflictModal'));
            conflictModal.show();
        }
    });
}


function loadInvitations() {
    $.ajax({
        url: "/api/invitations",
        type: "GET",
        success: function(data) {
            invitations = data;
            displayInvitations();
        },
        error: function(error) {
            console.error("Erreur lors du chargement des invitations:", error);
        }
    });
}

function accept(index) {
    const invitId = invitations[index].id;

    $.ajax({
        url: "/api/invitations/accept",
        type: "POST",
        data: { id_reunion: invitId },
        success: function(response) {
            console.log(`Une invitation à la réunion ${invitId} été accepté`);
            loadInvitations();
            loadParticipations();
        }
    });
}

function decline(index) {
    const invitId = invitations[index].id;

    $.ajax({
        url: "/api/invitations/decline",
        type: "POST",
        data: { id_reunion: invitId },
        success: function(response) {
            console.log("Une invitation à la réunion ${invitID} été refusé");
            loadInvitations();
        }
    });
}

function displayInvitations() {
    if (invitations.length === 0) {
        $('#propositions').hide();
        return;
    }

    $('#propositions').show();
    createReunionCarousel(invitations, 'invitationsContainer', 'invitCarousel', true, accept, decline, true);
}

// Fonctions pour les participations
function loadParticipations() {
    $.ajax({
        url: "/api/participations",
        type: "GET",
        success: function(data) {
            participations = data;
            displayCalendar(); 
            displayParticipationsViewer();
        },
        error: function(error) {
            console.error("Erreur lors du chargement des participations:", error);
        }
    });
}

function displayCalendar() {
    CalendarLib.createCalendar(participations, onDayClick);
}


//Met à jour le titre d'affichage des participations en fonction de la date
function updateParticipationTitle(day, month, year) {
    const today = new Date();
    const isToday = (day === today.getDate() && month === today.getMonth() && year === today.getFullYear());

    if (isToday) {
        $('#participation-title').text("Aujourd'hui");
    } else {
        $('#participation-title').text('Le ' + day + " " + CalendarLib.monthNames[month] + " " + year);
    }
}

function onDayClick(day) {
    const displayMonth = CalendarLib.getCurrentMonth();
    const displayYear = CalendarLib.getCurrentYear();

    updateParticipationTitle(day, displayMonth, displayYear);
    displayParticipationsForDay(day);
}

function displayParticipationsForDay(day) {
    const reunionIds = CalendarLib.getReunionsForDay(day);
    let reunionsForDay = [];

    for (let i = 0; i < reunionIds.length; i++) {
        for (let j = 0; j < participations.length; j++) {
            if (participations[j].id === reunionIds[i]) {
                reunionsForDay.push(participations[j]);
                break;
            }
        }
    }

    createReunionCarousel(reunionsForDay, 'participationsContainer', 'partCarousel', false, null, null, false);
}

function displayParticipationsViewer() {
    const today = date.getDate();
    const currentMonth = date.getMonth();
    const currentYear = date.getFullYear();

    updateParticipationTitle(today, currentMonth, currentYear);
    displayParticipationsForDay(today);
}

function processICSFile(file) {
    const reader = new FileReader();
    reader.onload = function(e) {
        const content = e.target.result;
        // On envoie le contenue du ics au serv
        uploadICSFile(content);
    };
    reader.readAsText(file);
}

function uploadICSFile(content) {
    $.ajax({
        url: '/api/upload-ics',
        type: 'POST',
        data: { icsContent: content },
        success: function(response) {
            alert('Fichier ICS importé avec succès!');
            // Rafraîchir les données après l'import
            loadInvitations();
        },
        error: function(error) {
            console.error('Erreur lors de l\'import du fichier ICS:', error);
            alert('Erreur lors de l\'import du fichier ICS. Veuillez réessayer.');
        }
    });
}

// Initialisation au chargement de la page
$(document).ready(function() {
    loadInvitations();
    loadParticipations();

    const dropZone = $('#ics');
    const fileInput = $('#ics input[type="file"]');

    // Pour empecher le comportement par défaut pour les événements de drag and drop
    ['dragenter', 'dragover', 'dragleave', 'drop'].forEach(eventName => {
        dropZone.on(eventName, function(e) {
            e.preventDefault();
            e.stopPropagation();
        });
    });

    dropZone.on('dragenter dragover', function() {
        dropZone.addClass('highlight');
    });

    dropZone.on('dragleave drop', function() {
        dropZone.removeClass('highlight');
    });

    // depot du ics
    dropZone.on('drop', function(e) {
        const files = e.originalEvent.dataTransfer.files;
        if (files.length > 0) {
            fileInput.prop('files', files);
            fileInput.trigger('change');
        }
    });

    // Traitement lorsqu'un fichier est sélectionné (via bouton ou drop)
    fileInput.on('change', function() {
        const file = this.files[0];
        if (file) {
            if (file.name.endsWith('.ics')) {
                // Traitement du fichier ICS
                processICSFile(file);
            } else {
                alert('Veuillez sélectionner un fichier .ics valide');
            }
        }
    });
});