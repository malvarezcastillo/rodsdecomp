do
  local local1 = {}

  local function JumpUnit(unit, height) -- lines 997-1019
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

  local function JumpUnits(unit1, unit2, height) -- lines 1023-1053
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
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit1)
    local1.jx2, local1.jy2, local1.jz2 = GetUnitOffset(unit2)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit1, local1.jx, local1.jy + local1.py, local1.jz)
      SetUnitOffset(unit2, local1.jx2, local1.jy2 + local1.py, local1.jz2)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1057-1061
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1065-1077
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1081-1087
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  SetWorkValue(0, GetCameraDist())
  ChangeCameraDist(115, 1)
  WaitCameraDist()
  LoadMesData("d0309.msg")
  PlayBgm(2)
  local1.HEROINE = LoadUnit(1, 19, 0)
  local1.RUCIFY = LoadUnit(2, 1, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  local1.x, local1.y, local1.z = -9.5, 1.0078, 4.3
  local1.x, local1.y, local1.z = -4.5, 1.0078, 9.2
  EventCameraMode()
  SetCameraPos(local1.x + 0.3, local1.y, local1.z + -0.25 + 0.3)
  SetUnitPos(0, local1.x + 0 - 0.8, local1.y, local1.z + 0 - 0.8)
  SetUnitPos(local1.RUCIFY, local1.x - 0.3 - 0.8, local1.y, local1.z + 0.1 - 0.8)
  SetUnitPos(local1.HEROINE, local1.x - 0.4 - 0.8, local1.y, local1.z - 0.4 - 0.8)
  SetEventMoveSpeedRate(0, 1)
  SetEventMoveSpeedRate(local1.HEROINE, 0.9)
  SetEventMoveSpeedRate(local1.RUCIFY, 1)
  MoveCamera(120, local1.x, local1.y, local1.z + -0.25)
  Fadein(true, false, 60)
  WaitFade()
  WaitMoveCamera()
  MoveUnit(0, local1.x + 0, local1.y, local1.z + 0)
  WaitMoveUnit(0)
  WaitTime(0.5)
  StartEmotion(0, 10)
  WaitTime(1)
  SetMes(24)
  WaitTime(0.5)
  EndEmotion(0)
  ChangeCameraDist(130, 80)
  MoveUnit(local1.RUCIFY, local1.x - 0.15, local1.y, local1.z + 0.15)
  WaitFrame(20)
  MoveUnit(local1.HEROINE, local1.x - 0.3, local1.y, local1.z - 0.3)
  WaitMoveUnit(local1.RUCIFY)
  SetUnitDir(local1.RUCIFY, 2)
  WaitCameraDist()
  SetMes(25)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(0.7)
  ChangeCameraDist(150, 100)
  MoveUnit(0, 1, 0, 1, true)
  WaitFrame(10)
  MoveUnit(local1.RUCIFY, 1, 0, 1, true)
  WaitFrame(10)
  MoveUnit(local1.HEROINE, 1, 0, 1, true)
  WaitFrame(10)
  WaitFrame(10)
  Fadeout(true, false, 0, 60)
  StopBgm(120)
  WaitFrame(120)
  WaitFade()
  WaitCameraDist()
  ChangeMap(71, 0, 0)
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  HideParty(0, true)
  local1.OTTAL = LoadUnit(20, 56, 0)
  local1.RUGERU = LoadUnit(20, 55, 0)
  local1.UNITHERO = LoadUnit(0, 0)
  local1.HEROINE = LoadUnit(1, 19, 0)
  local1.RUCIFY = LoadUnit(2, 1, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  RegistTalkInfoL("オッタル ", "Attar　", "Attar　", local1.OTTAL)
  RegistTalkInfoL("ルゲール ", "Lughill　", "Lughill　", local1.RUGERU)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitDir(local1.UNITHERO, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.OTTAL, 0)
  SetUnitDir(local1.RUGERU, 2)
  SetUnitPos(local1.UNITHERO, 0.27, 0.0078, 0.63)
  SetUnitPos(local1.HEROINE, 0.47, 0.0078, 0.63)
  SetUnitPos(local1.RUCIFY, 0.27, 0.0078, 0.83)
  SetUnitPos(local1.OTTAL, -0.258, 0.0078, -0.25)
  SetUnitPos(local1.RUGERU, -0.458, 0.0078, -0.05000000000000002)
  EventCameraMode()
  SetCameraPos(0.27, 0.0078, 0.38)
  SetEventMoveSpeedRate(local1.RUGERU, 0)
  SetEventMoveSpeedRate(local1.OTTAL, 0)
  SetEventMoveSpeedRate(local1.UNITHERO, 0.8)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.6)
  SetUnitAlpha(local1.UNITHERO, 0, 0.016666666666666666)
  SetUnitAlpha(local1.RUCIFY, 0, 0.016666666666666666)
  SetUnitAlpha(local1.HEROINE, 0, 0.016666666666666666)
  Fadein(true, false, 60)
  WaitTime(0.5)
  SetUnitPos(local1.UNITHERO, 0.67, 0.0078, 0.98)
  SetUnitAlpha(local1.UNITHERO, 1, 0.5)
  MoveUnit(local1.UNITHERO, 0.17, 0.0078, 0.53)
  WaitTime(0.5)
  SetUnitPos(local1.RUCIFY, 0.67, 0.0078, 0.98)
  SetUnitAlpha(local1.RUCIFY, 1, 0.5)
  MoveUnit(local1.RUCIFY, 0.27, 0.0078, 0.83)
  WaitTime(0.3)
  SetUnitPos(local1.HEROINE, 0.67, 0.0078, 0.98)
  SetUnitAlpha(local1.HEROINE, 1, 0.5)
  MoveUnit(local1.HEROINE, 0.52, 0.0078, 0.58)
  WaitMoveUnit(local1.HEROINE)
  WaitTime(0.5)
  MoveCameraToUnit(local1.RUGERU, 15)
  WaitMoveCamera()
  WaitTime(0.2)
  SetUnitDir(local1.RUGERU, 1)
  SetUnitDir(local1.OTTAL, 1)
  WaitTime(0.3)
  StartEmotion(local1.RUGERU, 0, 96, true)
  StartEmotion(local1.OTTAL, 0)
  SetMesAsync(0)
  JumpUnits(local1.RUGERU, local1.OTTAL, 0.5)
  WaitMes()
  WaitTime(0.5)
  MoveCameraToUnit(local1.OTTAL, 5)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(1)
  WaitTime(0.5)
  EndEmotion(local1.RUGERU)
  EndEmotion(local1.OTTAL)
  MoveCameraBetween(local1.RUGERU, local1.OTTAL, 10)
  WaitMoveCamera()
  WaitTime(0.1)
  StartEmotion(local1.RUGERU, 15, 96, false)
  StartEmotion(local1.OTTAL, 15, 96, false)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  EndEmotion(local1.RUGERU)
  EndEmotion(local1.OTTAL)
  MoveCamera(45, 0.1, 0, 0.3, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUGERU)
  MoveUnit(local1.UNITHERO, local1.x + 0.25, local1.y, local1.z + 0.25)
  SetMes(4)
  WaitTime(0.5)
  WaitMoveUnit(local1.UNITHERO)
  MoveCameraToUnit(local1.RUGERU, 10)
  WaitMoveCamera()
  StartEmotion(local1.RUGERU, 15, 96, false)
  StartEmotion(local1.OTTAL, 15, 96, false)
  SetMesAsync(5)
  SetUnitMotion(local1.RUGERU, 0)
  SetUnitFixMotionFlag(local1.RUGERU, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUGERU)
  local1.cnt = 20
  while local1.cnt > 0 do
    local1.x = local1.x - 0.005
    local1.z = local1.z - 0.005
    SetUnitPos(local1.RUGERU, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.RUGERU, 1)
  SetUnitFixMotionFlag(local1.RUGERU, false)
  SetUnitDir(local1.OTTAL, 0)
  WaitTime(0.5)
  SetUnitDir(local1.OTTAL, 1)
  WaitMes()
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(local1.RUGERU)
  EndEmotion(local1.OTTAL)
  MoveCameraBetween(local1.RUGERU, local1.UNITHERO, 15)
  WaitMoveCamera()
  WaitTime(0.5)
  PlayBgm(14)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  MoveCameraToUnit(local1.RUGERU, 10)
  WaitMoveCamera()
  WaitTime(0.1)
  StartEmotion(local1.RUGERU, 15, 96, false)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  EndEmotion(local1.RUGERU)
  MoveCameraToUnit(local1.UNITHERO, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  CharCameraMode(local1.UNITHERO)
  UnloadParts(local1.UNITHERO, 4)
  SetUnitMotion(local1.UNITHERO, 4)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x - 0.02
    local1.z = local1.z - 0.02
    SetUnitPos(local1.UNITHERO, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  WaitUnitMotion(local1.UNITHERO)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 10)
  PlaySe(30)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUGERU)
  CreateEffect(local1.x, local1.y + 0.3, local1.z, 2, 241)
  ShakeCamera(10, 0.5)
  SetCameraToUnit(local1.UNITHERO)
  MoveCamera(10, -0.15, 0, -0.15, true)
  SetUnitDir(local1.OTTAL, 0)
  SetUnitMotion(local1.RUGERU, 0)
  SetUnitFixMotionFlag(local1.RUGERU, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUGERU)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x - 0.025
    local1.z = local1.z - 0.025
    SetUnitPos(local1.RUGERU, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.RUGERU, 1)
  SetUnitFixMotionFlag(local1.RUGERU, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUGERU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 244)
  PlaySe(28, 80)
  ShakeCamera(10, 0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUGERU)
  local1.cnt = 30
  while local1.cnt > 0 do
    local1.x = local1.x + 0.0022
    local1.z = local1.z + 0.0022
    SetUnitPos(local1.RUGERU, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  StartEmotion(local1.OTTAL, 15, 96, false)
  WaitTime(0.5)
  SetUnitMotion(local1.OTTAL, 0)
  SetUnitFixMotionFlag(local1.OTTAL, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OTTAL)
  local1.cnt = 50
  while local1.cnt > 0 do
    local1.x = local1.x + 0.003
    local1.z = local1.z - 0.003
    SetUnitPos(local1.OTTAL, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.OTTAL, 1)
  SetUnitFixMotionFlag(local1.OTTAL, false)
  WaitTime(0.2)
  SetMes(11)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  MoveUnit(local1.UNITHERO, -0.11, 0, -0.11, true)
  ShakeCamera(10, 0.5)
  SetMes(13)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(local1.OTTAL)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  MoveUnit(local1.RUCIFY, local1.x + 0.35, local1.y, local1.z + 0.4)
  MoveCamera(60, 0.2, 0, 0.2, true)
  WaitFrame(30)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  MoveCameraToUnit(local1.UNITHERO, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local1.UNITHERO, 10, 96, false)
  WaitTime(1.5)
  EndEmotion(local1.UNITHERO)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveUnit(local1.UNITHERO, 0.12, 0, 0.12, true)
  SetMes(16)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCamera(45, -0.2, 0, -0.2, true)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraBetween(local1.UNITHERO, local1.RUCIFY, 80)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.UNITHERO, 10, 96, false)
  WaitTime(1.5)
  EndEmotion(local1.UNITHERO)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  MoveCamera(100, 0.2, 0, 0.15, true)
  MoveUnit(local1.RUCIFY, 0.3, 0, 0.3, true)
  WaitMoveUnit(local1.RUCIFY)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 3)
  WaitTime(0.5)
  StartEmotion(local1.RUCIFY, 10, 96, false)
  WaitTime(1.5)
  EndEmotion(local1.RUCIFY)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 1)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 0)
  MoveCamera(80, 0.2, 0, 0.15, true)
  MoveUnit(local1.RUCIFY, 0.67, 0.0078, 0.98)
  WaitTime(0.3)
  WaitMoveUnit(local1.RUCIFY)
  SetUnitAlpha(local1.RUCIFY, 0, 0.5)
  SetUnitDir(local1.HEROINE, 1)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 3)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  WaitTime(0.5)
  UnloadUnit(local1.RUCIFY)
  MoveUnit(local1.HEROINE, 0.67, 0.0078, 0.98)
  WaitMoveUnit(local1.HEROINE)
  SetUnitAlpha(local1.HEROINE, 0, 0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  UnloadUnit(local1.HEROINE)
  MoveCameraBetween(local1.RUGERU, local1.UNITHERO, 100)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.UNITHERO, 3)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.UNITHERO, 10, 96, false)
  WaitTime(1.5)
  EndEmotion(local1.UNITHERO)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.UNITHERO, 1)
  WaitTime(0.5)
  WaitTime(0.5)
  UnloadMesData()
  AddGuildFame(150)
  ChangeScript("/script/event/evt_0310.lbn")
  return
end
