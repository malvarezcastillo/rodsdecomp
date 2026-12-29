do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function JumpUnit(unit, height) -- lines 994-1005
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1007-1009
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1012-1015
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local local5 = GetCameraDist()
  ChangeMap(4, 1, 0)
  ChangeCameraDist(130)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.HEI1 = LoadUnit(20, 48)
  SetUnitPos(local1.HEI1, -7.9, 0.3579, -3.8)
  SetUnitPos(local1.RUCIFY, -8, 0.3579, -2)
  SetUnitDir(local1.HEI1, 0)
  SetUnitDir(local1.RUCIFY, 3)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("警備員", "Security　", "Security　", local1.HEI1)
  LoadMesData("d0801.msg")
  CharCameraMode(local1.RUCIFY)
  WaitTime(1)
  Fadein(true, false, 60)
  MoveUnit(local1.RUCIFY, 0, 0, -0.6, true)
  WaitFade()
  SetCameraToUnit(local1.RUCIFY)
  WaitTime(0.2)
  MoveCameraToUnit(local1.HEI1, 30)
  WaitMoveCamera()
  StartAutoEmotion(local1.HEI1, 0, 1, 96, true)
  WaitTime(0.2)
  MoveUnit(local1.HEI1, -0.1, 0, 0.3, true)
  WaitTime(0.5)
  SetMes(0)
  MoveCameraToUnit(local1.RUCIFY, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(1)
  MoveCameraToUnit(local1.HEI1, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(2)
  MoveCameraToUnit(local1.RUCIFY, 30)
  WaitMoveCamera()
  CharCameraMode(local1.RUCIFY)
  WaitTime(0.2)
  MoveUnit(local1.RUCIFY, 0, 0, -0.25, true)
  WaitTime(0.2)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.5)
  SetUnitMotion(local1.RUCIFY, 3)
  WaitUnitMotion(local1.RUCIFY)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  PlaySe(17)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.5)
  SetCameraToUnit(local1.RUCIFY)
  WaitTime(0.5)
  SetMes(3)
  MoveCameraToUnit(local1.HEI1, 30)
  WaitMoveCamera()
  CharCameraMode(local1.HEI1)
  StartEmotion(local1.HEI1, 15)
  WaitTime(0.5)
  SetUnitMotion(local1.HEI1, 0)
  SetUnitFixMotionFlag(local1.HEI1, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEI1)
  local1.cnt = 20
  while local1.cnt > 0 do
    local1.x = local1.x
    local1.z = local1.z - 0.015
    SetUnitPos(local1.HEI1, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.HEI1, 1)
  SetUnitFixMotionFlag(local1.HEI1, false)
  WaitTime(0.5)
  EndEmotion(local1.HEI1)
  WaitTime(0.5)
  SetMes(4)
  SetCameraToUnit(local1.HEI1)
  MoveCameraToUnit(local1.RUCIFY, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(5)
  MoveCameraToUnit(local1.HEI1, 30)
  WaitMoveCamera()
  CharCameraMode(local1.HEI1)
  StartAutoEmotion(local1.HEI1, 1, 1, 96, true)
  WaitTime(0.5)
  SetMes(6)
  MoveUnit(local1.HEI1, 0, 0, -0.25, true)
  WaitMoveUnit(local1.HEI1)
  SetUnitDir(local1.HEI1, 2)
  WaitTime(0.2)
  SetUnitDir(local1.HEI1, 3)
  WaitTime(0.5)
  SetMes(7)
  Fadeout(true, false, 0, 10)
  SetCameraToUnit(local1.HEI1)
  local1.HEI2 = LoadUnit(20, 48)
  local1.HEI3 = LoadUnit(20, 48)
  local1.HEI4 = LoadUnit(20, 48)
  SetEventMoveSpeedRate(local1.HEI2, 1.5)
  SetEventMoveSpeedRate(local1.HEI3, 1.5)
  SetEventMoveSpeedRate(local1.HEI4, 1.5)
  SetUnitPos(local1.HEI2, -8, 0.3579, -6.5)
  SetUnitPos(local1.HEI3, -8.8, 0.2229, -4)
  SetUnitPos(local1.HEI4, -7.12, 0.2229, -4)
  WaitFade()
  CharCameraMode(local1.HEI2)
  Fadein(true, false, 60)
  MoveUnit(local1.HEI2, 0, 0, 0.5, true)
  WaitFade()
  WaitTime(0.3)
  SetUnitMotion(local1.RUCIFY, 1)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetCameraToUnit(local1.HEI2)
  WaitTime(0.3)
  MoveCamera(30, -8, 0.3579, -4.5)
  WaitMoveCamera()
  WaitTime(0.3)
  MoveUnit(local1.HEI3, 0.6, 0, 0, true)
  WaitTime(0.3)
  MoveUnit(local1.HEI4, -0.65, 0, 0, true)
  WaitFade()
  MoveUnit(local1.HEI1, 0, 0, 0.25, true)
  WaitTime(1)
  MoveCameraToUnit(local1.RUCIFY, 30)
  WaitMoveCamera()
  CharCameraMode(local1.RUCIFY)
  WaitTime(0.5)
  MoveUnit(local1.RUCIFY, 0, 0, -0.55, true)
  WaitMoveUnit(local1.RUCIFY)
  SetUnitDir(local1.RUCIFY, 3)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 2)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(8)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetUnitMotion(local1.RUCIFY, 3)
  PlaySe(17)
  WaitUnitMotion(local1.RUCIFY)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.5)
  SetMes(9)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEI1)
  UnloadUnit(local1.HEI2)
  UnloadUnit(local1.HEI3)
  UnloadUnit(local1.HEI4)
  UnloadMesData()
  ClearTalkInfo()
  OffGameFlag(4000)
  ChangeScript("/script/event/evt_0802.lbn")
  return
end
