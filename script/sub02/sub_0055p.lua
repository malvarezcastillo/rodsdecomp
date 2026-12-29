do
  local local1 = {}
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  OnGameFlag(1949)

  local function MoveCameraToUnit(unit, duration) -- lines 1008-1010
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1012-1018
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc - 0.1 + -0.25)
  end

  local function MoveUnitBy(unit, distanceX, distanceZ, frames) -- lines 1020-1038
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

  local function PlacePartyNearHero() -- lines 1041-1072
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

  ChangeMap(13, 0, 0)
  ChangeCameraDist(110, 1)
  WaitCameraDist()
  DispExtraCharacter(false)
  OnGameFlag(4000)
  local1.HEROINE = LoadUnit(1, 22)
  local1.VISERUK = LoadUnit(3, 5)
  local1.SUC = LoadUnit(19, 105)
  SetUnitAlpha(local1.SUC, 0.7, 0.03333333333333333)
  SetUnitMotion(local1.VISERUK, 8)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  local1.x, local1.y, local1.z = -9.22, 0.0078, -8.1
  local1.x2, local1.y2, local1.z2 = local1.x + 0.8, local1.y, local1.z - 1.6
  if GetWorkValue(0) ~= 0 and GetWorkValue(1) ~= 0 then
    local1.x = GetWorkValue(0)
    local1.z = GetWorkValue(1)
  end
  SetUnitPos(local1.VISERUK, local1.x, local1.y, local1.z)
  SetUnitPos(local1.SUC, local1.x2, local1.y2, local1.z2)
  if GetWorkValue(2) ~= 0 and GetWorkValue(3) ~= 0 and GetWorkValue(4) ~= 0 then
    local1.x2 = GetWorkValue(2)
    local1.y2 = GetWorkValue(3)
    local1.z2 = GetWorkValue(4)
    SetUnitOffset(local1.SUC, local1.x2, local1.y2, local1.z2)
  else
    local1.x2, local1.y2, local1.z2 = GetUnitOffset(local1.SUC)
    SetUnitOffset(local1.SUC, local1.x2, local1.y2 + 0.1, local1.z2)
  end
  SetUnitPos(0, local1.x + 0.15, local1.y, local1.z + 0.4)
  SetUnitPos(local1.HEROINE, local1.x + 0.4, local1.y, local1.z + 0.6)
  SetUnitDir(0, 0)
  SetUnitDir(local1.HEROINE, 2)
  SetUnitDir(local1.VISERUK, 2)
  SetUnitDir(local1.SUC, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0, 80)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK, 80)
  EventCameraMode()
  LoadMesData("s0055.msg")
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  SetUnitMotion(0, 8)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HEROINE, 1)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitUnitMotion(0)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(58)
  WaitTime(0.5)
  ChangeCameraDist(130, 60)
  MoveCameraToUnit(local1.SUC, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local1.SUC, 1, 100)
  PlaySe(54)
  WaitTime(1)
  EndEmotion(local1.SUC)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SUC)
  PlaySe(119)
  local local6 = 0
  SetUnitAlpha(local1.SUC, 0, 0.5)
  local1.add = 0
  for local7 = 0, 15 do
    local1.add = local1.add + local7 * 0.003
    SetUnitPos(local1.SUC, local1.x + local1.add, local1.y, local1.z + local1.add / 2)
    Pass()
    local1.add = local1.add * -1
    SetUnitPos(local1.SUC, local1.x + local1.add, local1.y, local1.z + local1.add / 2)
    Pass()
    local1.add = local1.add * -1
  end
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  SetUnitPos(local1.SUC, local1.x + 0.3, local1.y, local1.z - 0.6)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SUC)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  PlaySe(185)
  SetUnitAlpha(local1.SUC, 0.7, 0.5)
  for local8 = 15, 0, -1 do
    local1.add = local1.add - local8 * 0.003
    SetUnitPos(local1.SUC, local1.x + local1.add, local1.y, local1.z + local1.add / 2)
    Pass()
    local1.add = local1.add * -1
    SetUnitPos(local1.SUC, local1.x + local1.add, local1.y, local1.z + local1.add / 2)
    Pass()
    local1.add = local1.add * -1
  end
  StopBgm(120)
  StartAutoEmotion(local1.HEROINE, 0, 1, 96, true)
  MoveCameraToUnit(local1.HEROINE, 15)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.2)
  StartEmotion(local1.HEROINE, 15)
  SetEventMoveSpeedRate(local1.HEROINE, 0)
  MoveUnitBy(local1.HEROINE, -0.05, 0.1, 45)
  WaitTime(0.8)
  MoveUnitBy(local1.HEROINE, -0.05, 0.1, 45)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 1, 10)
  WaitFade()
  local1.RUCIFY = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  local1.x, local1.y, local1.z = -9.22, 0.0078, -8.1
  SetUnitPos(local1.RUCIFY, local1.x - 0.4, local1.y, local1.z + 0.2)
  SetUnitPos(local1.LICIRU, local1.x - 0.3, local1.y, local1.z + 0.5)
  SetUnitDir(local1.RUCIFY, 2)
  SetUnitDir(local1.LICIRU, 2)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetUnitMotion(local1.RUCIFY, 8)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetUnitMotion(local1.LICIRU, 8)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  PlaySe(92)
  local1.eff00 = CreateEffect(local1.x, local1.y, local1.z, 2, 261, true, 2)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(local1.HEROINE)
  Fadeout(true, false, 1, 1)
  WaitFade()
  PlaySe(154)
  MoveCameraToUnit(local1.HEROINE, 1)
  ChangeCameraDist(100, 1)
  Fadein(true, false, 10)
  WaitFade()
  SetMes(59)
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  MoveCameraToUnit(local1.SUC, 1)
  ChangeCameraDist(120, 1)
  Fadein(true, false, 10)
  WaitFade()
  local1.x, local1.y, local1.z = GetUnitPos(local1.SUC)
  CreateEffect(local1.x, local1.y, local1.z, 2, 217)
  PlaySe(414)
  WaitTime(0.2)
  ShakeCamera(-1, 0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 10)
  SetUnitMotion(local1.SUC, 7)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitAlpha(local1.SUC, 0, 0.5)
  WaitTime(0.5)
  ShakeCamera(10, 0.3)
  WaitTime(0.5)
  WaitTime(0.5)
  DeleteEffect(local1.eff00)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  CreateEffect(local1.x, local1.y, local1.z, 2, 24)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 1)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  MoveCameraToUnit(local1.VISERUK, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitMotion(local1.VISERUK, 9)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.VISERUK, 1)
  WaitTime(0.5)
  SetMes(60)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 0, 1, 96, true)
  SetUnitDir(local1.HEROINE, 3)
  MoveCameraToUnit(0, 60)
  WaitTime(0.5)
  SetUnitMotion(0, 9)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.2)
  SetUnitMotion(local1.RUCIFY, 9)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.2)
  SetUnitMotion(local1.LICIRU, 9)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  SetMes(61)
  WaitTime(0.5)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1, 96, true)
  SetUnitMotion(0, 7)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.2)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  SetUnitDir(0, 1)
  SetUnitMotion(local1.VISERUK, 7)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  WaitTime(0.2)
  SetUnitMotion(local1.VISERUK, 1)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  SetUnitDir(local1.VISERUK, 1)
  SetUnitMotion(local1.RUCIFY, 7)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.2)
  SetUnitMotion(local1.RUCIFY, 1)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitMotion(local1.LICIRU, 7)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.2)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.HEROINE, 60)
  WaitTime(0.5)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetMes(62)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(63)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(local1.HEROINE)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetUnitPos(local1.SUC, local1.x + 0.5, 0.0078, local1.z - 0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SUC)
  SetUnitFixMotionFlag(local1.SUC, false)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.1)
  PlayBgm(27)
  SetFieldBgmNo(27)
  WaitTime(0.5)
  for local9 = 0, 15 do
    local1.add = local1.add + local9 * 0.003
  end
  PlaySe(185)
  SetUnitAlpha(local1.SUC, 0.7, 0.5)
  for local10 = 15, 0, -1 do
    local1.add = local1.add - local10 * 0.003
    SetUnitPos(local1.SUC, local1.x + local1.add, local1.y, local1.z + local1.add / 2)
    Pass()
    local1.add = local1.add * -1
    SetUnitPos(local1.SUC, local1.x + local1.add, local1.y, local1.z + local1.add / 2)
    Pass()
    local1.add = local1.add * -1
  end
  SetUnitMotion(local1.SUC, 7)
  WaitUnitMotion(local1.SUC)
  SetUnitFixMotionFlag(local1.SUC, false)
  Fadeout(true, false, 1, 1)
  WaitFade()
  local1.x, local1.y, local1.z = GetUnitPos(local1.SUC)
  CreateEffect(local1.x, local1.y, local1.z, 2, 128, false, 1.5)
  PlaySe(58)
  MoveCamera(60, 0, 0, -0.2, true)
  ChangeCameraDist(100, 60)
  SetUnitAlpha(local1.SUC, 1, 0.03333333333333333)
  Fadein(true, false, 30)
  WaitFade()
  WaitCameraDist()
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitMotion(local1.SUC, 3)
  SetUnitFixMotionFlag(local1.SUC, false)
  WaitTime(0.4)
  Fadeout(true, false, 1, 1)
  WaitFade()
  PlaySe(72)
  ShakeCamera(30, 0.5)
  Fadein(true, false, 30)
  SetUnitDir(0, 2)
  SetUnitDir(local1.VISERUK, 2)
  SetUnitDir(local1.RUCIFY, 2)
  SetUnitDir(local1.LICIRU, 2)
  SetUnitDir(local1.HEROINE, 2)
  WaitTime(0.5)
  WaitTime(0.5)
  ChangeCameraDist(120, 10)
  MoveCameraToUnit(0, 10)
  WaitMoveCamera()
  WaitTime(0.1)
  StartAutoEmotion(0, 0, 1, 96, true)
  WaitTime(0.5)
  SetMes(64)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 30)
  WaitFade()
  OffGameFlag(1949)
  OffGameFlag(1948)
  UnloadMesData()
  ClearTalkInfo()
  local1.x, local1.y, local1.z = GetUnitPos(0)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.SUC)
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitDir(0, 2)
  CharCameraMode(0)
  ChangeCameraDist(GetWorkValue(7), 1)
  WaitCameraDist()
  local1.SUC = LoadUnit(19, 105)
  local1.INC = LoadUnit(19, 106)
  local1.x, local1.y, local1.z = local1.x + 0.7, local1.y, local1.z - 0.7
  SetUnitPos(local1.SUC, local1.x + 0.1, local1.y, local1.z + 0.05)
  SetUnitPos(local1.INC, local1.x - 0.1, local1.y, local1.z - 0.05)
  SetUnitScriptFile(local1.SUC, "/script/sub02/sub_0055r.lbn")
  SetUnitScriptFile(local1.INC, "/script/sub02/sub_0055r.lbn")
  PartyIn(1, GetWorkValue(5))
  PartyIn(2, GetWorkValue(6))
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
