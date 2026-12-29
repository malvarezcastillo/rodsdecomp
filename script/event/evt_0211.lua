OnGameFlag(4001)
OnGameFlag(4004)
OnGameFlag(4000)
OnGameFlag(4006)
OnGameFlag(4007)
do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function JumpUnit(unit, height) -- lines 1006-1017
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

  local function MoveCameraToUnit(unit, duration) -- lines 1019-1021
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1023-1029
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1034-1065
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

  Fadeout(true, true, 0, 60)
  WaitFade()
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), false)
  end
  DeleteAllEnemy()
  PartyIn(0, 0)
  HideParty(1, true)
  HideParty(2, true)
  LoadMesData("d0211.msg")
  OnGameFlag(4001)
  OnGameFlag(4000)
  local1.HEROINE = LoadUnit(1, 19)
  local1.rusifi = LoadUnit(2, 1)
  local1.colm = LoadUnit(20, 54, 0)
  local1.WILOW = LoadUnit(19, 78, 0)
  OnGameFlag(4004)
  SetUnitScriptFile(local1.WILOW, "/script/event/evt_0212.lbn")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  EventCameraMode()
  SetUnitDir(local1.WILOW, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  RegistTalkInfoL("子供", "Kid　", "Kid　", local1.colm)
  SetUnitPos(0, -9.6, 0.5078, -5.9)
  SetUnitPos(local1.HEROINE, -9.1, 0.5078, -5.8)
  SetUnitPos(local1.rusifi, -9.7, 0.5078, -5.7)
  SetUnitPos(local1.colm, -8.5, 0.5078, -9.600000000000001)
  SetUnitPos(local1.WILOW, -9, 0.5078, -9.4)
  SetCameraPos(-8, 0.5078, -10.05)
  SetEventMoveSpeedRate(0, 0.7)
  SetEventMoveSpeedRate(local1.HEROINE, 0.7)
  SetEventMoveSpeedRate(local1.rusifi, 0.7)
  SetEventMoveSpeedRate(local1.colm, 0.5)
  Fadein(true, false, 60)
  MoveUnit(local1.colm, -8, 0.5078, -9.8)
  WaitMoveUnit(local1.colm)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.colm, 1)
  WaitTime(0.6)
  SetUnitDir(local1.colm, 2)
  WaitTime(0.6)
  SetUnitDir(local1.colm, 1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  StartEmotion(local1.colm, 5)
  PlaySe(55)
  SetUnitDir(local1.colm, 2)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  EndEmotion(local1.colm)
  MoveCamera(100, -0.3, 0, 0.2, true)
  SetEventMoveSpeedRate(local1.WILOW, 0.2)
  MoveUnit(local1.WILOW, 0.5, 0, -0.1, true)
  WaitTime(0.5)
  StopBgm(120)
  WaitMoveCamera()
  PlaySe(86, 64)
  WaitTime(0.5)
  WaitTime(0.7)
  PlaySe(86)
  WaitTime(0.3)
  SetUnitDir(local1.colm, 0)
  WaitTime(0.5)
  StartAutoEmotion(local1.colm, 0, 0.7, 96, true)
  JumpUnit(local1.colm, 0.5)
  WaitTime(0.6)
  PlayBgm(27)
  SetFieldBgmNo(27)
  SetMesAsync(1)
  StartEmotion(local1.colm, 15, 96, false)
  WaitMes()
  WaitTime(0.5)
  PlaySe(86)
  MoveUnit(local1.WILOW, 0.2, 0, -0.05, true)
  MoveCamera(180, 0.2, 0, -0.05, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.colm)
  local1.cnt = 30
  SetUnitMotion(local1.colm, 0)
  SetUnitFixMotionFlag(local1.colm, false)
  while local1.cnt > 0 do
    local1.x = local1.x + 0.002
    local1.z = local1.z - 0.001
    SetUnitPos(local1.colm, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.colm, 1)
  SetUnitFixMotionFlag(local1.colm, false)
  WaitTime(0.5)
  PlaySe(86)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.colm)
  local1.cnt = 30
  SetUnitMotion(local1.colm, 0)
  SetUnitFixMotionFlag(local1.colm, false)
  while local1.cnt > 0 do
    local1.x = local1.x + 0.002
    local1.z = local1.z - 0.001
    SetUnitPos(local1.colm, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.colm, 1)
  SetUnitFixMotionFlag(local1.colm, false)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 30)
  WaitFade()
  SetCameraPos(-10.1, 0.5078, -6.6)
  Fadein(true, false, 30)
  MoveUnit(0, -10.1, 0.5078, -6.6)
  MoveUnit(local1.HEROINE, -9.8, 0.5078, -6.4)
  MoveUnit(local1.rusifi, -10.3, 0.5078, -6.1)
  WaitTime(0.7)
  SetMesAsync(2)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 0, 0.7, 96, true)
  SetUnitDir(local1.HEROINE, 2)
  StartAutoEmotion(0, 0, 0.7)
  SetUnitDir(0, 2)
  StartAutoEmotion(local1.rusifi, 0, 0.7)
  SetUnitDir(local1.rusifi, 2)
  WaitMes()
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  MoveCameraBetween(local1.WILOW, local1.colm, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(local1.colm)
  JumpUnit(local1.WILOW, 0.5)
  local1.se = PlaySe(105)
  ShakeCamera(30, 0.5)
  StartAutoEmotion(local1.colm, 0, 0.7, 96, false)
  JumpUnit(local1.colm, 1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetUnitMotion(local1.rusifi, 2)
  SetUnitFixMotionFlag(local1.rusifi, false)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(30, local1.x + 0.2, local1.y, local1.z - 0.21 + -0.25)
  MoveUnit(0, 0.1, 0, -0.21, true)
  WaitMoveUnit(0)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(4)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.colm)
  local1.eff = CreateEffect(local1.x, local1.y, local1.z, 2, 30)
  SetEventMoveSpeedRate(0, 1.5)
  SetEventMoveSpeedRate(local1.HEROINE, 1.5)
  SetEventMoveSpeedRate(local1.rusifi, 1.5)
  MoveUnit(0, 0.7, 0, -1.5, true)
  MoveUnit(local1.HEROINE, 0.7, 0, -1.5, true)
  MoveUnit(local1.rusifi, 0.7, 0, -1.5, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.WILOW)
  MoveCamera(60, local1.x, local1.y, local1.z - 0.1 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(local1.WILOW, 0, 0.7, 130, true)
  SetUnitDir(local1.WILOW, 0)
  WaitTime(1.5)
  SetUnitMotion(local1.WILOW, 3)
  SetUnitFixMotionFlag(local1.WILOW, false)
  WaitTime(0.4)
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 10)
  ChangeCameraDist(120, 5)
  PlaySe(67)
  WaitCameraDist()
  ChangeCameraDist(130, 5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  DeleteEffect(local1.eff)
  PartyIn(0, 0)
  SetUnitDir(0, 2)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), true)
  end
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.rusifi)
  UnloadUnit(local1.colm)
  UnloadMesData()
  OnGameFlag(5)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
