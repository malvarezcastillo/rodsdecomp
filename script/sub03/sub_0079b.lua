Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 1003-1007
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1011-1023
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1027-1033
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function TurnToUnit(unit, target) -- lines 1037-1067
    local1.x1, local1.y1, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(target)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  local function JumpUnit(unit, height) -- lines 1071-1093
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

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  local1.OTTAR = LoadUnit(20, 56)
  local1.x, local1.y, local1.z = 0.5, 0.0078, -0.6
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitPos(local1.OTTAR, local1.x - 1, local1.y, local1.z + 1)
  SetEventMoveSpeedRate(local1.OTTAR, 1)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("オッタル ", "Attar　", "Attar　", local1.OTTAR)
  SetUnitDir(0, 4)
  SetUnitDir(local1.OTTAR, 2)
  EventCameraMode()
  LoadMesData("s0079b.msg")
  SetCameraPos(5, 0, -5.25)
  Fadein(true, false, 1)
  WaitFade()
  Fadeout(true, false, 1, 15)
  WaitFade()
  WaitTime(1)
  SetCameraPos(-1.95, 0.0078, -1.6700000000000002)
  MoveCamera(210, -1.63, 0.0078, -2.0999999999999996)
  Fadein(true, false, 30)
  WaitFrame(180)
  Fadeout(true, false, 1, 30)
  WaitFade()
  SetCameraPos(0.65, 0.0078, -2.69)
  MoveCamera(210, 1.45, 0.0078, -2.01)
  Fadein(true, false, 30)
  WaitFrame(180)
  Fadeout(true, false, 1, 30)
  WaitFade()
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetCameraPos(local1.x, local1.y, local1.z - 0.25 - 0.7)
  MoveCamera(150, local1.x, local1.y, local1.z - 0.25 - 0.1)
  Fadein(true, false, 30)
  WaitFrame(90)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  MoveCameraToUnit(0, 30)
  x, y, z = GetUnitPos(0)
  MoveUnit(local1.OTTAR, x - 0.3, y, z + 0.3)
  WaitMoveUnit(local1.OTTAR)
  WaitFrame(20)
  StartAutoEmotion(local1.OTTAR, 0, 1)
  PlaySe(41)
  JumpUnit(local1.OTTAR, 0.4)
  WaitTime(1)
  SetMes(2)
  WaitTime(0.5)
  TurnToUnit(0, local1.OTTAR)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  JumpUnit(local1.OTTAR, 0.4)
  JumpUnit(local1.OTTAR, 0.4)
  SetMes(8)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 0.9)
  PlaySe(55)
  WaitTime(1)
  SetMes(9)
  WaitTime(0.5)
  StartAutoEmotion(local1.OTTAR, 9, 1)
  PlaySe(538)
  WaitTime(1)
  SetMes(10)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 0.9)
  PlaySe(55)
  WaitTime(1)
  SetMes(11)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  StartAutoEmotion(local1.OTTAR, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(12)
  MoveUnit(local1.OTTAR, -0.1, 0, -0.45, true)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  WaitMoveUnit(local1.OTTAR)
  TurnToUnit(local1.OTTAR, 0)
  SetMes(14)
  WaitTime(0.5)
  TurnToUnit(0, local1.OTTAR)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  x, y, z = GetUnitPos(local1.OTTAR)
  MoveUnit(0, x + 0.25, y, z)
  TurnToUnit(0, local1.OTTAR)
  SetMes(17)
  WaitTime(0.5)
  x, y, z = GetUnitPos(0)
  MoveCamera(60, x, y, z + -0.25)
  WaitMoveCamera()
  SetMes(18)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OTTAR)
  CreateEffect(local1.x + 0.07, local1.y + 0.25, local1.z + 0.1, 2, 236)
  PlaySe(115, 60)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  SetMes(52)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.OTTAR, 0.5)
  SetMes(34)
  WaitTime(0.5)
  SetUnitDir(0, 2)
  MoveUnit(local1.OTTAR, 0.1, 0, -0.1, true)
  WaitFrame(10)
  PlaySe(555)
  WaitTime(1)
  WaitMoveUnit(local1.OTTAR)
  TurnToUnit(0, local1.OTTAR)
  SetMes(35)
  WaitTime(0.5)
  TurnToUnit(local1.OTTAR, 0)
  SetMes(36)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  StartAutoEmotion(local1.OTTAR, 10, 1.5)
  WaitTime(1.5)
  SetMes(39)
  WaitTime(0.5)
  SetMes(40)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  StartAutoEmotion(local1.OTTAR, 10, 1.5)
  SetBgmVolume(0, 120)
  WaitTime(2)
  ShakeCamera(-1, 0.2)
  PlaySe(555)
  WaitFrame(30)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.OTTAR, 0, 1)
  WaitTime(1.5)
  ShakeCamera(30, 0.1)
  SetMes(43)
  WaitTime(0.5)
  PlayBgm(22)
  SetMes(44)
  WaitTime(0.5)
  SetMes(45)
  WaitTime(0.5)
  SetMes(46)
  WaitTime(0.5)
  StartEmotion(local1.OTTAR, 15)
  SetMes(47)
  WaitTime(0.5)
  EndEmotion(local1.OTTAR)
  SetMes(48)
  WaitTime(0.5)
  SetMes(49)
  WaitTime(0.5)
  SetMes(50)
  WaitTime(0.5)
  SetMes(51)
  WaitTime(0.5)
  SetBgmVolume(0, 120)
  SetEventMoveSpeedRate(local1.OTTAR, 1)
  MoveUnit(0, -2, 0, 2, true)
  MoveUnit(local1.OTTAR, -2, 0, 2, true)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetQuestID(79)
  SetQuestTown(0)
  OnGameFlag(1604)
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  WaitMoveUnit(0)
  WaitMoveUnit(local1.OTTAR)
  UnloadUnit(local1.OTTAR)
  ChangeScript("/script/sub03/sub_0079b2.lbn")
  return
end
