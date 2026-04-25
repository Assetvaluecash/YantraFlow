"""
Logic Testing for YantraFlow Perception Engine
Author: Dr. Aurthur Vimalachandran, PhD
"""

import unittest
import numpy as np
from YantraFlow.perception.edge_inference import EdgeInference

class TestAIPerception(unittest.TestCase):
    def setUp(self):
        self.ai = EdgeInference("mock_model.engine")

    def test_inference_shape(self):
        # Create mock frame
        frame = np.zeros((480, 640, 3), dtype=np.uint8)
        warn, fps = self.ai.run_collision_avoidance(frame)
        self.assertIsInstance(warn, bool)
        self.assertGreater(fps, 0)

    def test_reproducibility(self):
        # Ensure FPS calculation is consistent
        frame = np.random.randint(0, 255, (480, 640, 3), dtype=np.uint8)
        _, fps1 = self.ai.run_collision_avoidance(frame)
        _, fps2 = self.ai.run_collision_avoidance(frame)
        self.assertAlmostEqual(fps1, fps2, delta=50)

if __name__ == '__main__':
    print("Starting YantraFlow Perception Logic Tests...")
    unittest.main()
