// WeatherStation.ino: two pages, and the pressure trend over three hours.
import { approach } from '../kit.js';
const PAGE_MS = 4000, TREND_MIN = 10, TREND_POINTS = 18, TREND_SPEED = 600;

export function trend(pressures, now) {
  if (pressures.length < 6) return 'Trend in 1 hour';
  const change = now - pressures[0];
  if (change > 1.5) return 'Rising, clearing';
  return change < -1.5 ? 'Falling, unrest' : 'Steady';
}

export default {
  speed: 1,
  note: 'The display changes page every four seconds, as on the desk. Only the pressure history runs faster: one second is ten minutes.',
  controls: [
    { type: 'range', id: 'air', label: 'Air pressure at sea level', min: 985, max: 1035, value: 1012, unit: 'hPa' },
    { type: 'range', id: 'warmth', label: 'Temperature', min: -10, max: 45, step: 0.5, value: 28, unit: '°C' },
    { type: 'range', id: 'damp', label: 'Humidity', min: 10, max: 100, value: 61, unit: '%' },
    { type: 'switch', id: 'sensor', label: 'Sensor connected', value: true },
  ],
  create: (c) => ({ pressure: c.air, pressures: [c.air], sinceTrend: 0, pressurePage: true, nextPage: 0, top: '', bottom: '' }),
  step(s, c, dt, now) {
    s.pressure = approach(s.pressure, c.air, 0.5, dt); // about 20 minutes on the faster clock
    s.sinceTrend += dt * TREND_SPEED / 60;
    if (s.sinceTrend >= TREND_MIN) { s.sinceTrend = 0; s.pressures = [...s.pressures, s.pressure].slice(-TREND_POINTS); }
    if (!c.sensor) { s.top = 'No BME280'; s.bottom = 'Check wiring'; s.nextPage = now; return; }
    if (now >= s.nextPage) { s.nextPage = now + PAGE_MS; s.pressurePage = !s.pressurePage; }
    s.top = s.pressurePage ? `${s.pressure.toFixed(1)} hPa` : `${c.warmth.toFixed(1)}°C`;
    s.bottom = s.pressurePage ? trend(s.pressures, s.pressure) : `${c.damp}% humidity`;
  },
  outputs: (s) => [['Pressure history', `${Math.min(180, (s.pressures.length - 1) * 10)} min`]],
  mount(stage, { lcd }, s) {
    const show = lcd(stage);
    return () => show(s.top, s.bottom);
  },
};
