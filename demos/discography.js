/* Ajasont discography data.
 * Each release: title, type ("album" | "ep" | "single"), year, series flag
 * for the annual Home for the Holidays run, optional note, and links.
 * Releases without a verified per-release URL fall back to the artist pages.
 */

const ARTIST_LINKS = {
  spotify:      'https://open.spotify.com/artist/0s905FLbkxtxs1BpOnMw5W',
  appleMusic:   'https://music.apple.com/us/artist/ajasont/1491558479',
  tidal:        'https://tidal.com/artist/17724985',
  soundcloud:   'https://soundcloud.com/ajasont-music',
  qobuz:        'https://www.qobuz.com/us-en/label/ajasont/download-streaming-albums/824556',
  yandex:       'https://music.yandex.ru/album/10134771',
  unitedmasters:'https://unitedmasters.com/m/heartonmyshoulder',
  website:      'https://www.ajasont.com/music'
};

const RELEASES = [
  {
    title: '2',
    type: 'single',
    year: 2025,
    note: 'One of the top songs on the Apple Music artist page.',
    links: {}
  },
  {
    title: 'Home For The Holidays 6 — EP',
    type: 'ep',
    year: 2024,
    holiday: true,
    note: 'Sixth entry in the annual holiday series. Features "Wrapping Paper."',
    links: {}
  },
  {
    title: 'Home For The Holidays 5 — EP',
    type: 'ep',
    year: 2023,
    holiday: true,
    links: {}
  },
  {
    title: 'Home For The Holidays 4 — EP',
    type: 'ep',
    year: 2022,
    holiday: true,
    links: {}
  },
  {
    title: 'Heart on my Shoulder',
    type: 'single',
    year: 2022,
    note: 'Single released spring 2022.',
    links: {
      unitedmasters: 'https://unitedmasters.com/m/heartonmyshoulder',
      soundcloud: 'https://soundcloud.com/ajasont-music/heart-on-my-shoulder'
    }
  },
  {
    title: 'Home For The Holidays 3 — EP',
    type: 'ep',
    year: 2021,
    holiday: true,
    note: 'Released December 17, 2021.',
    links: {}
  },
  {
    title: 'Home For The Holidays 2 — EP',
    type: 'ep',
    year: 2020,
    holiday: true,
    links: {}
  },
  {
    title: 'Lucky Me',
    type: 'single',
    year: 2020,
    links: {
      yandex: 'https://music.yandex.ru/album/10134771'
    }
  },
  {
    title: 'Ho Ho Home For The Holidays — EP',
    type: 'ep',
    year: 2019,
    holiday: true,
    note: 'The 5-track EP that started the annual holiday tradition. Released December 20, 2019.',
    links: {
      unitedmasters: 'https://unitedmasters.com/m/hohohomefortheholidays'
    }
  },
  {
    title: 'Truth?',
    type: 'album',
    year: 2013,
    note: 'Songs written over 4–5 years about identity and the difficult parts of life. Includes "Thaddeus." Released August 4, 2013.',
    links: {}
  }
];

const TYPE_LABELS = { album: 'Album', ep: 'EP', single: 'Single' };

function getReleases(filter) {
  if (!filter || filter === 'all') return RELEASES;
  if (filter === 'holiday') return RELEASES.filter(function (r) { return r.holiday; });
  return RELEASES.filter(function (r) { return r.type === filter; });
}
