/* podaynam.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the name of the day in the Positivist calendar.
   Each day in the Positivist calendar is not only defined by a 
   day number within a month, but also has a corresponding name, 
   somewhat along the lines of the Zoroastrian calendar.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the date
      for which the name is desired.
      
   OUTPUTS:
   1. Returned by routine, string, the name of the input day.
   
   NOTES:
   1. If the output of this routine is assigned to a buffer, the 
      area assigned must be large to hold the longest string returned, 
      which is 30 characters, including the terminating null.
      
   2. Applications using this routine should be careful to note that
      some of the names returned include a trailing Roman numeral. 
      Hence, the use of Roman numerals as part of a date formatting 
      scheme may be confused.
      
   3. This routine returns NULL for invalid dates. No other validation 
      is performed, and no warning is issued in this case.
   
   4. The Positivist calendar defines alternate names to be used
      in leap years for SOME days. Where the calendar does NOT 
      define such an alternate, the common year name is used. 
      
   5. Note that names are not unique. The name 'Madame de Stael', for
      example, appears both as a leap year alternate for month 8, 
      day 24 and also as a common year Principal for month 10, day 19.
*/

#include <stdio.h>
#include "positiv2.h"

char *positivist_day_name (struct DATE_INFO *date)
{
   char *tab1 [13] [28] = 
                   {{"Prometheus", "Hercules", "Orpheus", "Ulysses",
                     "Lycurgus", "Romulus", "Numa", "Belus", 
                     "Sesostris", "Menu", "Cyrus", "Zoroaster",
                     "The Druids", "Buddah", "Fo Hi", "Lao Tze",
                     "Meng Tze", "Theocrats of Tibet", "Theocrats of Japan",
                     "Mano-Capac", "Confucius", "Abraham", "Samuel",
                     "Solomon", "Isaiah", "Saint John the Baptist",
                     "Haroun-al-Raschid", "Muhammad"},

                     {"Hesiod", "Tyrtaeus", "Anacreon", "Pindar",
                     "Sophocles", "Theocritus", "Aeschylus", "Scopas",
                     "Zeuxis", "Ictinus", "Praxiteles", "Lysippus",
                     "Apelles", "Phidias", "Aesop", "Plautus", 
                     "Terence", "Phaedrus", "Juvenal", "Lucian",
                     "Aristophanes", "Ennius", "Lucretius", "Horace",
                     "Tibullus", "Ovid", "Lucan", "Virgil"},
                     
                     {"Anaximander", "Anaximenes", "Heraclitus", 
                     "Anaxagoras", "Democritus", "Herodotus", "Thales",
                     "Solon", "Xenophanes", "Empodocles", "Thucydides",
                     "Archytas", "Appolonius of Tyana", "Pythagoras",
                     "Aristippus", "Antisthenes", "Zeno", "Cicero",
                     "Epictetus", "Tacitus", "Socrates", "Xenocrates",
                     "Philo of Alexandria", "Saint John the Evangelist",
                     "Saint Justin", "Saint Clement of Alexandria",
                     "Origen", "Plato"},
                     
                     {"Theophrastus", "Herophilus", "Erasistratus", 
                     "Celsus", "Galen", "Avicenna", "Hippocrates",
                     "Euclid", "Aristaeus", "Theodosius of Bithynia",
                     "Hero", "Pappus", "Diophantus", "Apollonius",
                     "Eudoxus", "Pytheas", "Aristarchus", "Eratosthenes",
                     "Ptolemy", "Albategnius", "Hipparchus", "Varro",
                     "Columella", "Vitruvius", "Strabo", "Frontinus",
                     "Plutarch", "Pliny the Elder"},
                     
                     {"Miltiades", "Leonidas", "Aristides", "Cimon",
                     "Xenophon", "Phocion", "Themistocles", "Pericles",
                     "Philip", "Demosthenes", "Ptolemy Lagus", 
                     "Philopoemen", "Polybius", "Alexander", 
                     "Junius Brutus", "Camillus", "Fabricius", "Hannibal",
                     "Paulus Aemilius", "Marius", "Scipio", "Augustus",
                     "Vespasian", "Hadrian", "Antonius", "Papinian",
                     "Alexander Severns", "Trajan"},
                     
                     {"Saint Luke", "Saint Cyprian", "Saint Athansius",
                     "Saint Jerome", "Saint Ambrose", "Saint Monica",
                     "Saint Augustine", "Constantine", "Theodosius",
                     "Saint Chrysostom", "Saint Pulcheria", 
                     "Saint Genevieve of Paris", "Saint Gregory the Great",
                     "Hildebrand", "Saint Benedict", "Saint Boniface",
                     "Saint Isidore of Seville", "Lanfranc", "Heloise",
                     "Architects of the Middle Ages", "Saint Bernard",
                     "Saint Francis Xavier", "Saint Charles Borromeo",
                     "Saint Theresa", "Saint Vincent de Paul", "Bourdalone",
                     "William Penn", "Bossuet"},
                     
                     {"Theodoric the Great", "Pelayo", "Otho the Great", 
                     "Saint Henry", "Villers", "Don John of Austria", 
                     "Alfred", "Charles Martel", "El Cid", "Richard I",
                     "Joan of Arc", "Albuquerque", "Bayard", "Godfrey",
                     "Saint Louis the Great", "Gerbert", "Peter the Hermit",
                     "Suger", "Alexander III", "Saint Francis of Assisi",
                     "Innocent III", "Saint Clotilde", "Saint Bathilda",
                     "Saint Stephen of Hungary", "Saint Elizabeth of Hungary",
                     "Blanche of Castille", "Saint Ferdinand III", 
                     "Saint Louis"},
                     
                     {"The Troubadors", "Bocaccio", "Rabelais", "Cervantes",
                     "La Fontaine", "De Foe", "Ariosto", "Leonardo da Vinci",
                     "Michelangelo", "Holbein", "Poussin", "Velasquez",
                     "Teniers", "Raphael", "Froissart", "Camoens", 
                     "The Spanish Romancers", "Chateaubriand", "Walter Scott",
                     "Manzoni", "Tasso", "Petrarca", "Thomas a Kempis",
                     "Madame De Lafayette", "Fenelon", "Klopstock", "Byron",
                     "Milton"},
                     
                     {"Marco Polo", "Jacques Coeur", "Vasco de Gama", 
                     "Napier", "Lacaille", "Cook", "Columbus", 
                     "Benvenuto Cellini", "Amontons", "Harrison", "Dollond",
                     "Arkwright", "Conte", "Vaucanson", "Stevin", 
                     "Mariotte", "Papin", "Black", "Jouffroy", "Dalton",
                     "Watt", "Bernard de Palissy", "Guglielmini", 
                     "Duhamel du Monceau", "Saussure", "Coulomb", "Carnot",
                     "Montgolfier"},
                     
                     {"Lopez de Vega", "Moreto", "Rojas", "Otway",
                     "Lessing", "Goethe", "Calderon", "Tirso", "Vondel",
                     "Racine", "Voltaire", "Metastasio", "Schiller",
                     "Corneille", "Alarcon", "Madame de Motteville",
                     "Madame de Sevigne", "Lesage", "Madame de Stael",
                     "Fielding", "Moliere", "Pergolese", "Sacchini",
                     "Gluck", "Beethoven", "Rossini", "Bellini", "Mozart"},
                     
                     {"Albertus Magnus", "Roger Bacon", "Saint Bonneventura",
                     "Ramus", "Montaigne", "Campenella", 
                     "Saint Thomas Aquinas", "Hobbes", "Pascal", "Locke",
                     "Vauvenargues", "Diderot", "Cabanis", "Lord Bacon",
                     "Grotius", "Fontenelle", "Vico", "Feret", "Montesquieu",
                     "Boffon", "Leibniz", "Robertson", "Adam Smith", 
                     "Kant", "Condorcet", "Joseph de Maistre", "Hegel",
                     "Hume"},
                     
                     {"Marie de Molina", "Cosmo de Medici the Elder",
                     "Philippe de Comines", "Isabella of Castille",
                     "Charles V", "Henri IV", "Louis XI", "L'Hopital",
                     "Barneveldt", "Gustavus Adolphus", "De Witt", 
                     "Ruyter", "William III", "William the Silent",
                     "Ximenes", "Sully", "Mazarin", "Colbert", "D'Aranda",
                     "Turgot", "Richelieu", "Sidney", "Franklin",
                     "Washington", "Jefferson", "Bolivar", "Francia",
                     "Cromwell"},
                     
                     {"Copernicus", "Kepler", "Huyghens", "James Bernouilli",
                     "Bradley", "Volta", "Galileo", "Vieta", "Wallis", 
                     "Clairaut", "Euler", "D'Alembert", "Lagrange",
                     "Newton", "Bergmann", "Priestley", "Cavendish",
                     "Guyton Morveau", "Berthollet", "Berzelius",
                     "Lavoisier", "Harvey", "Boerhaave", "Linnaeus",
                     "Haller", "Lamarck", "Broussais", "Gall"}
                     };
         
   char *tab2 [13] [28] = 
                   {{"Calmus", "Theseus", "Tiresias", "Ulysses",
                     "Lycurgus", "Romulus", "Numa", "Semiramus", 
                     "Sesostris", "Menu", "Cyrus", "Zoroaster",
                     "Ossian", "Buddah", "Fo Hi", "Lao Tze",
                     "Meng Tze", "Theocrats of Tibet", "Theocrats of Japan",
                     "Mano-Capac", "Tamehameha", "Joseph", "Samuel",
                     "David", "Isaiah", "Saint John the Baptist",
                     "Haroun-al-Raschid", "Abderrahman"},
                     
                     {"Hesiod", "Sappho", "Anacreon", "Pindar",
                     "Euripides", "Longus", "Aeschylus", "Scopas",
                     "Zeuxis", "Ictinus", "Praxiteles", "Lysippus",
                     "Apelles", "Phidias", "Pilpay", "Plautus", 
                     "Menander", "Phaedrus", "Juvenal", "Lucian",
                     "Aristophanes", "Ennius", "Lucretius", "Horace",
                     "Tibullus", "Ovid", "Lucan", "Virgil"},
                     
                     {"Anaximander", "Anaximenes", "Heraclitus", 
                     "Anaxagoras", "Leucippus", "Herodotus", "Thales",
                     "Solon", "Xenophanes", "Empodocles", "Thucydides",
                     "Philolaus", "Appolonius of Tyana", "Pythagoras",
                     "Aristippus", "Antisthenes", "Zeno", "Pliny the Younger",
                     "Arrian", "Tacitus", "Socrates", "Xenocrates",
                     "Philo of Alexandria", "Saint John the Evangelist",
                     "Saint Irenaus", "Saint Clement of Alexandria",
                     "Tertullian", "Plato"},
                     
                     {"Theophrastus", "Herophilus", "Erasistratus", 
                     "Celsus", "Galen", "Averrhoes", "Hippocrates",
                     "Euclid", "Aristaeus", "Theodosius of Bithynia",
                     "Clesibius", "Pappus", "Diophantus", "Apollonius",
                     "Aratus", "Nearchus", "Berosus", "Sosigenes",
                     "Ptolemy", "Nasir-Eddin", "Hipparchus", "Varro",
                     "Columella", "Vitruvius", "Strabo", "Frontinus",
                     "Plutarch", "Pliny the Elder"},
                     
                     {"Miltiades", "Leonidas", "Aristides", "Cimon",
                     "Xenophon", "Epaminondas", "Themistocles", "Pericles",
                     "Philip", "Demosthenes", "Ptolemy Lagus", 
                     "Philopoemen", "Polybius", "Alexander", 
                     "Junius Brutus", "Cincinnatus", "Regulus", "Hannibal",
                     "Paulus Aemilius", "The Gracchi", "Scipio", "Maecenas",
                     "Titus", "Nerra", "Marcus Aurelius", "Ulpian",
                     "Aetius", "Trajan"},
                     
                     {"Saint James", "Saint Cyprian", "Saint Athansius",
                     "Saint Jerome", "Saint Ambrose", "Saint Monica",
                     "Saint Augustine", "Constantine", "Theodosius",
                     "Saint Basil", "Marcian", 
                     "Saint Genevieve of Paris", "Saint Gregory the Great",
                     "Hildebrand", "Saint Anthony", "Saint Austin",
                     "Saint Bruno", "Saint Anselm", "Beatrice",
                     "Saint Benedict the Less", "Saint Bernard",
                     "Ignatius Loyola", "Frederick Borromeo",
                     "Catherine of Sienna", "Abbe de V. Epee", 
                     "Claude Fleury", "George Fox", "Bossuet"},
                     
                     {"Theodoric the Great", "Pelayo", "Henry the Fowler", 
                     "Saint Henry", "La Vallette", "John Sobieski", 
                     "Alfred", "Charles Martel", "Tancred", "Saladin",
                     "Marina", "Sir Walter Raleigh", "Bayard", "Godfrey",
                     "Leo IV", "Peter Damian", "Peter the Hermit",
                     "Saint Eligius", "Becket", "Saint Dominic",
                     "Innocent III", "Saint Clotilde", 
                     "Saint Mathilda of Tuscany",
                     "Matthew Corvinus", "Saint Elizabeth of Hungary",
                     "Blanche of Castille", "Alfonso X", 
                     "Saint Louis"},
                     
                     {"The Troubadors", "Chaucer", "Swift", "Cervantes",
                     "Burns", "Goldsmith", "Ariosto", "Titian",
                     "Paul Veronese", "Rembrandt", "Lesueur", "Murillo",
                     "Rubens", "Raphael", "Joinville", "Spenser", 
                     "The Spanish Romancers", "Chateaubriand", 
                     "James Fenimore Cooper", "Manzoni", "Tasso", 
                     "Petrarca", "Louis of Granada and Bunyan",
                     "Madame de Stael", "Saint Francis of Sales", 
                     "Gessner", "Elisa Mercoeur and Shelley",
                     "Milton"},
                     
                     {"Chardin", "Gresham", "Magellan", 
                     "Briggs", "Delambre", "Tasman", "Columbus", 
                     "Benvenuto Cellini", "Wheatstone", "Pierre Leroy", 
                     "Graham", "Jacquard", "Conte", "Vaucanson", 
                     "Torricelli", "Boyle", "Worcester", "Black", 
                     "Fulton", "Thilorier", "Watt", "Bernard de Palissy", 
                     "Riquet", "Bourgelat", "Bouguer", "Borda", "Vauban",
                     "Montgolfier"},
                     
                     {"Montalvan", "Guillem de Castro", "Guevara", "Otway",
                     "Lessing", "Goethe", "Calderon", "Tirso", "Vondel",
                     "Racine", "Voltaire", "Alfieri", "Schiller",
                     "Corneille", "Alarcon", "Madame Roland",
                     "Lady Montagu", "Sterne", "Miss Edgworth",
                     "Richardson", "Moliere", "Palestrina", "Gretry",
                     "Lully", "Handel", "Weber", "Donizetti", "Mozart"},
                     
                     {"John of Salisbury", "Raymond Lully", "Joachim",
                     "The Cardinal Cusa", "Erasmus", "Sir Thomas More", 
                     "Saint Thomas Aquinas", "Spinoza", "Giordano Bruno", 
                     "Malbranche", "Madame de Lambert", "Duclos", 
                     "George Leroy", "Lord Bacon", "Cujas", "Maupertuis", 
                     "Herder", "Winckelmann", "D'Aguesseau",
                     "Oken", "Leibniz", "Gibbon", "Dunoyer", 
                     "Fichte", "Ferguson", "Bonald", "Sophie Germain",
                     "Hume"},
                     
                     {"Marie de Molina", "Cosmo de Medici the Elder",
                     "Guicciardini", "Isabella of Castille",
                     "Sixtus V", "Henri IV", "Louis XI", "L'Hopital",
                     "Barneveldt", "Gustavus Adolphus", "De Witt", 
                     "Ruyter", "William III", "William the Silent",
                     "Ximenes", "Oxenstiern", "Wolpole", "Louis XIV", 
                     "Pombal", "Camponmanes", "Richelieu", "Lambert", 
                     "Hampden", "Kosciusko", "Madison", 
                     "Toussaint L'Overture", "Francia", "Cromwell"},
                     
                     {"Tycho Brahe", "Halley", "Varignon", "John Bernouilli",
                     "Romer", "Sauveur", "Galileo", "Harriott", "Fermat", 
                     "Poinsot", "Monge", "Daniel Bernouilli", 
                     "Joseph Fourier", "Newton", "Scheele", "Davy", 
                     "Cavendish", "Geoffroy", "Berthollet", "Ritter",
                     "Lavoisier", "Charles Bell and Barthez", "Stahl", 
                     "Bernard de Jussieu", "Vicq d'Azyr", "Blainville", 
                     "Margagni", "Gall"}
                     };

   int y, m, d;
         
   if (!valid_date_positivist (date))
      return (NULL);

   y = date->year;
   m = date->month;
   d = date->day;
   
   if (positivist_leap_year (y))
      {
      if (m < 14)
         return (tab2 [m - 1] [d - 1]);
      else
         {
         if (m == 14)
            return ("Festival of All the Dead");
         else
            return ("Festival of Holy Women");   
         }      
      }
   else
      {
      if (m < 14)
         return (tab1 [m - 1] [d - 1]);
      else
         return ("Festival of All the Dead");
      }
}
