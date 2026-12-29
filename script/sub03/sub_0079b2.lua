ChangeMapDefaultPos(77, 0, 0)
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 1001-1005
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1009-1021
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveUnitBy(unit, distanceX, distanceZ, frames) -- lines 1025-1063
    SetUnitMotion(unit, 0)
    SetUnitFixMotionFlag(unit, false)
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    local1.cnt = frames
    while local1.cnt > 0 do
      local1.a = local1.a + distanceX / frames
      local1.c = local1.c + distanceZ / frames
      SetUnitPos(unit, local1.a, local1.b, local1.c)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
    SetUnitMotion(unit, 1)
    SetUnitFixMotionFlag(unit, false)
  end

  local function JumpUnit(unit, height) -- lines 1067-1089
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

  local function PlacePartyNearHero() -- lines 1095-1157
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  OnGameFlag(4000)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  local1.OTTAR = LoadUnit(20, 56)
  local1.AGI = LoadUnit(19, 82)
  local1.x, local1.y, local1.z = -12.5, 0.0078, -12.73
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitPos(local1.OTTAR, local1.x - 0.3, local1.y, local1.z + 0.3)
  SetUnitPos(local1.AGI, local1.x + 0.5, local1.y, local1.z - 0.9)
  SetUnitAlpha(local1.AGI, 0, 0.016666666666666666)
  WaitTime(0.016666666666666666)
  SetEventMoveSpeedRate(local1.OTTAR, 1.2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("オッタル ", "Attar　", "Attar　", local1.OTTAR)
  SetUnitDir(0, 4)
  SetUnitDir(local1.OTTAR, 2)
  SetUnitDir(local1.AGI, 0)
  EventCameraMode()
  LoadMesData("s0079b2.msg")
  SetCameraPos(local1.x, local1.y, -14.6)
  MoveCamera(180, local1.x, local1.y, local1.z - 0.25 - 0.1)
  StartEmotion(local1.OTTAR, 11)
  Fadein(true, false, 60)
  WaitFade()
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.OTTAR, 45)
  WaitMoveCamera()
  WaitTime(0.7)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  EndEmotion(local1.OTTAR)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartEmotion(0, 15)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  EndEmotion(0)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  StartEmotion(local1.OTTAR, 22)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  StopBgm(60)
  MoveCameraToUnit(local1.AGI, 45)
  WaitMoveCamera()
  EndEmotion(local1.OTTAR)
  local1.x, local1.y, local1.z = GetUnitPos(local1.AGI)
  CreateEffect(local1.x, local1.y, local1.z + 0.1, 2, 120, false, 0.5)
  CreateEffect(local1.x, local1.y, local1.z + 0.1, 2, 120, false, 1)
  CreateEffect(local1.x, local1.y, local1.z + 0.1, 2, 120, false, 2)
  Fadeout(true, false, 0, 1)
  WaitFade()
  PlaySe(395)
  Fadein(true, false, 60)
  SetUnitAlpha(local1.AGI, 0.7, 1)
  WaitTime(0.5)
  WaitTime(1)
  SetUnitDir(0, 2)
  MoveCameraToUnit(0, 10)
  WaitMoveCamera()
  WaitTime(0.1)
  PlayBgm(27)
  StartAutoEmotion(0, 0, 0.7, 96, true)
  StartAutoEmotion(local1.OTTAR, 0, 0.7)
  WaitTime(1)
  StartEmotion(local1.OTTAR, 15)
  SetMes(7)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  EndEmotion(local1.OTTAR)
  SetMes(9)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.OTTAR, 7)
  WaitMoveCamera()
  WaitTime(0.1)
  SetUnitDir(0, 0)
  SetMes(10)
  WaitTime(0.5)
  StartEmotion(local1.OTTAR, 15)
  SetMes(11)
  WaitTime(0.5)
  SetUnitDir(0, 2)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  EndEmotion(local1.OTTAR)
  MoveUnit(local1.OTTAR, -0.5, 0, 1.2, true)
  WaitMoveUnit(local1.OTTAR)
  SetUnitDir(local1.OTTAR, 2)
  WaitTime(0.5)
  MoveCamera(60, -0.5, 0, 1.2, true)
  WaitMoveCamera()
  WaitTime(1)
  SetMes(14)
  WaitTime(0.5)
  SetMesAsync(15)
  SetEventMoveSpeedRate(local1.OTTAR, 0)
  MoveUnitBy(local1.OTTAR, -0.1, 0.1, 45)
  WaitMes()
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.OTTAR, 1)
  MoveUnit(local1.OTTAR, -0.3, 0, 1.5, true)
  WaitTime(1.5)
  MoveCameraToUnit(local1.AGI, 120)
  WaitTime(1)
  SetMes(16)
  WaitTime(0.5)
  WaitMoveCamera()
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(20, local1.x + 0.2, local1.y, local1.z - 0.25 - 0.2)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  StopBgm(60)
  Fadeout(true, false, 1, 1)
  WaitFade()
  MoveCameraToUnit(local1.AGI, 1)
  PlaySe(77)
  Fadein(true, false, 10)
  WaitFade()
  StartAutoEmotion(0, 0, 1)
  WaitTime(0.7)
  Fadeout(true, false, 1, 1)
  WaitFade()
  PlaySe(77)
  Fadein(true, false, 10)
  WaitFade()
  Fadeout(true, false, 1, 1)
  WaitFade()
  PlaySe(77)
  Fadein(true, false, 10)
  WaitFade()
  ClearTalkInfo()
  SetMes(18)
  WaitTime(0.5)
  SetUnitMotion(local1.AGI, 3)
  WaitTime(0.6)
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 60)
  local1.x, local1.y, local1.z = GetUnitPos(local1.AGI)
  CreateEffect(local1.x, local1.y, local1.z + 0.1, 2, 120, false, 0.5)
  CreateEffect(local1.x, local1.y, local1.z + 0.1, 2, 120, false, 1)
  CreateEffect(local1.x, local1.y, local1.z + 0.1, 2, 120, false, 2)
  SetMesAsync(19)
  ShakeCamera(90, 0.5)
  PlaySe(82)
  SetUnitAlpha(local1.AGI, 0, 1)
  local1.x, local1.y, local1.z = GetUnitOffset(local1.AGI)
  local1.cnt = 60
  while local1.cnt > 0 do
    local1.y = local1.y + 8.333333333333334E-4
    SetUnitOffset(local1.AGI, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  WaitMes()
  WaitTime(0.5)
  WaitTime(1)
  MoveCameraToUnit(0, 90)
  WaitMoveCamera()
  WaitTime(1)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetMes(20)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  PlayBgm(8, 0)
  SetBgmVolume(127, 120)
  WaitTime(1)
  SetMes(21)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadUnit(local1.OTTAR)
  UnloadUnit(local1.AGI)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  OffGameFlag(4000)
  Fadein(true, true, 60)
  WaitFade()
end
