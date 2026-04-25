import { useState, useEffect } from 'react';
import { Shield, ShieldAlert, Target, Activity, Radio, Cpu, Navigation, Award } from 'lucide-react';

function App() {
  const [isJammed, setIsJammed] = useState(false);
  const [time, setTime] = useState('00:00:00');

  useEffect(() => {
    const timer = setInterval(() => {
      const date = new Date();
      setTime(date.toISOString().split('T')[1].split('.')[0] + 'Z');
    }, 1000);

    const jammer = setInterval(() => {
      setIsJammed(true);
      setTimeout(() => setIsJammed(false), 4000);
    }, 10000);

    return () => { clearInterval(timer); clearInterval(jammer); };
  }, []);

  return (
    <div className="dashboard-container">
      <header className="header">
        <div className="header-title">
          <Navigation size={24} style={{ display: 'inline', marginRight: '10px', color: '#FF9933' }} />
          YANTRAFLOW OS v1.0 | LEAD: DR. AURTHUR VIMALACHANDRAN, PHD
        </div>
        <div>STATION_ID: BENGALURU_CTRL | {time}</div>
        <div className={`status-badge ${isJammed ? 'alert' : ''}`}>
          {isJammed ? (
            <><ShieldAlert size={16} style={{ display: 'inline', marginRight: '5px' }} /> EMERGENCY: DARK_MODE</>
          ) : (
            <><Shield size={16} style={{ display: 'inline', marginRight: '5px' }} /> SECURE_LINK_ACTIVE</>
          )}
        </div>
      </header>

      <div className="panel">
        <div className="panel-title">MISSION TELEMETRY (YANTRAFLOW)</div>
        <div className="telemetry-row"><span>ALTITUDE:</span><span>42.5m</span></div>
        <div className="telemetry-row"><span>VELOCITY:</span><span>{isJammed ? '3.0 m/s (LIMIT)' : '14.2 m/s'}</span></div>
        <div className="telemetry-row"><span>GPS_FIX:</span><span>BENGALURU_HQ</span></div>
        <div className="telemetry-row"><span>PACKET_SIGN:</span><span style={{color:'#00ff00'}}>AUTHENTIC (Ed25519)</span></div>

        <div className="panel-title" style={{ marginTop: '40px' }}>SYSTEM HEALTH</div>
        <div className="telemetry-row"><span><Cpu size={16}/> RT_CORE:</span><span>1000 Hz</span></div>
        <div className="telemetry-row"><span><Target size={16}/> VISION_AI:</span><span>32 FPS</span></div>
        <div className="telemetry-row"><span><Award size={16}/> PROJECT:</span><span>Dr. Vimalachandran Labs</span></div>
      </div>

      <div className="panel" style={{ padding: 0 }}>
        <div className="camera-feed">
          <div className="crosshair"></div>
          <div className={`bbox ${isJammed ? 'danger' : ''}`} style={{ top: isJammed ? '30%' : '40%', left: isJammed ? '40%' : '45%', width: isJammed ? '200px' : '100px', height: isJammed ? '250px' : '120px', transition: 'all 0.3s ease' }}>
            <div className="bbox-label">{isJammed ? 'TARGET: OBSTACLE [BRAKING]' : 'TARGET: CLEAR'}</div>
          </div>
          <div style={{ position: 'absolute', bottom: '10px', left: '10px', fontSize: '0.8rem', color: 'var(--text-muted)' }}>
            CUSTOM_BINARY_LINK | DR_VIMALACHANDRAN_YANTRAFLOW_v1.0
          </div>
        </div>
      </div>

      <div className="panel">
        <div className="panel-title"><Radio size={16} style={{display:'inline'}}/> TACTICAL EVENT LOG</div>
        <div className="log-entry">[{time}] System: YantraFlow Boot Sequence Complete.</div>
        <div className="log-entry">[{time}] Link: Custom Binary Protocol Handshake OK.</div>
        {isJammed && (
          <div className="log-entry critical">[{time}] Alert: Anomaly detected! AI Takeover initiated.</div>
        )}
      </div>
    </div>
  );
}

export default App;
