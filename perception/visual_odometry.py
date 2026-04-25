import cv2
import numpy as np

class VisualOdometry:
    """
    Computes delta-velocity (speed and direction) using Optical Flow.
    This acts as the 'eyes to the ground' when GPS is jammed.
    """
    def __init__(self):
        # Lucas-Kanade optical flow parameters
        self.lk_params = dict(
            winSize=(15, 15),
            maxLevel=2,
            criteria=(cv2.TERM_CRITERIA_EPS | cv2.TERM_CRITERIA_COUNT, 10, 0.03)
        )
        
        # ShiTomasi corner detection parameters
        self.feature_params = dict(
            maxCorners=100,
            qualityLevel=0.3,
            minDistance=7,
            blockSize=7
        )
        
        self.old_gray = None
        self.p0 = None
        
        # Conversion factor connecting pixel movement to meters/sec (requires height context)
        self.focal_length = 800.0 
        
    def step(self, frame, current_altitude_meters):
        """
        Process a new frame from the downward-facing camera.
        Returns: estimated velocity vector (vx, vy, vz)
        """
        gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
        
        # Initialize tracking points on first frame
        if self.old_gray is None or self.p0 is None or len(self.p0) < 10:
            self.old_gray = gray
            self.p0 = cv2.goodFeaturesToTrack(self.old_gray, mask=None, **self.feature_params)
            return (0.0, 0.0, 0.0)
            
        # Calculate Optical Flow
        p1, st, err = cv2.calcOpticalFlowPyrLK(self.old_gray, gray, self.p0, None, **self.lk_params)
        
        if p1 is None:
            self.p0 = cv2.goodFeaturesToTrack(self.old_gray, mask=None, **self.feature_params)
            return (0.0, 0.0, 0.0)
            
        # Select good points
        good_new = p1[st == 1]
        good_old = self.p0[st == 1]
        
        # Calculate pixel displacement
        displacements = good_new - good_old
        if len(displacements) == 0:
            return (0.0, 0.0, 0.0)
            
        # Average pixel displacement
        avg_dx = np.median(displacements[:, 0])
        avg_dy = np.median(displacements[:, 1])
        
        # Convert pixels to meters per frame (simplified math)
        # Real math: V = (dx * Z) / f, where Z is altitude, f is focal length
        vx = (avg_dx * current_altitude_meters) / self.focal_length
        vy = (avg_dy * current_altitude_meters) / self.focal_length
        
        # Now update previous frame and points
        self.old_gray = gray.copy()
        self.p0 = good_new.reshape(-1, 1, 2)
        
        # Return estimated ground velocity. Note: at 30fps, multiple this by 30 to get m/s
        return (vx * 30.0, vy * 30.0, 0.0)

if __name__ == "__main__":
    print("[INIT] Visual Odometry Engine ready for Dark Mode navigation.")
