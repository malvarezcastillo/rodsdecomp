do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 997-1053
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    elseif local1.dir == 4 then
      local1.dir = 2
    elseif local1.dir == 7 then
      local1.dir = 0
    elseif local1.dir == 5 then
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

  local function local3(arg1, arg2) -- lines 1057-1069
    local1.a, local1.b, local1.c = GetUnitPos(arg1)
    local1.aa, local1.b, local1.cc = GetUnitPos(arg2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.b) / 2
    local1.c = (local1.c + local1.cc) / 2
    return local1.a, local1.b, local1.c
  end

  local function JumpUnit(unit, height) -- lines 1073-1095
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

  local function MoveUnitBy(unit, distanceX, distanceZ, frames) -- lines 1097-1127
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    local1.cnt = frames
    while local1.cnt > 0 do
      local1.a = local1.a + distanceX / frames
      local1.c = local1.c + distanceZ / frames
      SetUnitPos(unit, local1.a, local1.b, local1.c)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
  end

  local function TurnToUnit(unit, target) -- lines 1131-1161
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

  SetBgmVolume(0, 120)
  Fadeout(true, true, 0, 60)
  OnGameFlag(4000)
  WaitTime(0.5)
  local1.dir = GetUnitDir(0)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveUnit(0, local1.x, local1.y, local1.z)
  WaitMoveUnit(0)
  SetUnitDir(0, local1.dir)
  WaitFrame(30)
  DeleteAllEnemy()
  WaitFade()
  if GetJob(0) == 3 then
    UnloadParts(0, 4)
    LoadParts(0, 13, 4)
  elseif GetJob(0) == 5 then
    UnloadParts(0, 4)
    LoadParts(0, 18, 4)
  elseif GetJob(0) == 10 then
    UnloadParts(0, 4)
    LoadParts(0, 32, 4)
  end
  HideParty(1, true)
  HideParty(2, true)
  LoadMesData("d0429.msg")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  local1.HEROINE = LoadUnit(1, 66)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.OUGONTYUU = LoadUnit(19, 71)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 0)
  SetUnitDir(local1.HEROINE, 2)
  SetUnitDir(local1.OUGONTYUU, 1)
  SetUnitPos(0, 2.9, 0, -11.4)
  SetUnitPos(local1.RUCIFY, 3.1, 0, -11.8)
  SetUnitPos(local1.HEROINE, 2.6, 0, -11.3)
  SetUnitPos(local1.OUGONTYUU, 2.75, 0, -11.75)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  EventCameraMode()
  SetCameraPos(2.9, 0, -12)
  PlayBgm(4)
  Fadein(true, false, 120)
  MoveCamera(120, 2.9, 0, -11.75)
  WaitFade()
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(0)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(local1.OUGONTYUU, 5, 1, 50)
  PlaySe(55)
  WaitTime(0.5)
  MoveCamera(40, -0.1, 0, -0.1, true)
  local1.frm = 30
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  local1.x01, local1.y, local1.z01 = GetUnitPos(local1.OUGONTYUU)
  local1.x01 = local1.x01 - 0.1
  local1.z01 = local1.z01 - 0.1
  while local1.frm > 0 do
    local1.r = (30 - local1.frm) / 30
    local1.x = local1.x + (local1.x01 - local1.x) * local1.r
    local1.z = local1.z + (local1.z01 - local1.z) * local1.r
    SetUnitPos(local1.OUGONTYUU, local1.x, local1.y, local1.z)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  WaitTime(0.5)
  JumpUnit(local1.OUGONTYUU, 0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 97)
  PlaySe(182)
  SetEventMoveSpeedRate(local1.OUGONTYUU, 3)
  WaitTime(1)
  MoveUnit(local1.OUGONTYUU, 0.3, 0, -0.2, true)
  local1.frm = 10
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  local1.x01, local1.y, local1.z01 = GetUnitPos(local1.RUCIFY)
  local1.x01 = local1.x01 - 0.1
  local1.z01 = local1.z01 - 0.3
  while local1.frm > 0 do
    local1.r = (10 - local1.frm) / 10
    local1.x = local1.x + (local1.x01 - local1.x) * local1.r
    local1.z = local1.z + (local1.z01 - local1.z) * local1.r
    SetUnitPos(local1.RUCIFY, local1.x, local1.y, local1.z)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  StartAutoEmotion(local1.OUGONTYUU, 0, 1)
  PlaySe(41)
  WaitTime(0.25)
  StartAutoEmotion(local1.RUCIFY, 23, 1)
  PlaySe(53)
  WaitTime(0.5)
  SetUnitMotion(local1.RUCIFY, 3)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitFrame(20)
  PlaySe(26)
  SetUnitMotion(local1.OUGONTYUU, 7)
  SetUnitFixMotionFlag(local1.OUGONTYUU, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 4)
  MoveCamera(20, -0.1, 0, 0.05, true)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x - 0.02
    local1.z = local1.z + 0.01
    SetUnitPos(local1.OUGONTYUU, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  local1.magicA = CreateEffect(local1.x, local1.y + 0.01, local1.z, 2, 23)
  PlaySe(514)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  CreateEffect(local1.x + 1.3, local1.y, local1.z + 0.2, 2, 172)
  SetEventMoveSpeedRate(local1.OUGONTYUU, 4)
  MoveUnit(local1.OUGONTYUU, 1.3, 0, 0.2, true)
  MoveCamera(20, 1.3, 0, 0.2, true)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  DeleteEffect(local1.magicA)
  PlaySe(411)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  TurnToUnit(0, local1.OUGONTYUU)
  TurnToUnit(local1.RUCIFY, local1.OUGONTYUU)
  WaitMoveUnit(local1.OUGONTYUU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 171)
  PlaySe(30)
  SetUnitMotion(local1.OUGONTYUU, 7)
  SetUnitFixMotionFlag(local1.OUGONTYUU, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 4)
  MoveCamera(20, -0.2, 0, 0.1, true)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x - 0.04
    local1.z = local1.z + 0
    SetUnitPos(local1.OUGONTYUU, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  local1.efe5 = CreateEffect(local1.x, local1.y, local1.z, 2, 30)
  TurnToUnit(0, local1.OUGONTYUU)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  CreateEffect(local1.x, local1.y, local1.z, 2, 78)
  PlaySe(114)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  MoveCamera(15, 0.4, 0, -0.2, true)
  if GetJob(0) ~= 2 and GetJob(0) ~= 9 then
    SetUnitMotion(0, 3)
    SetUnitFixMotionFlag(0, false)
    MoveUnitBy(0, 0.5, -0.2, 15)
    PlaySe(217)
  else
    SetUnitMotion(0, 6)
    SetUnitFixMotionFlag(0, false)
  end
  WaitTime(0.25)
  if GetJob(0) == 2 or GetJob(0) == 9 then
    local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
    CreateEffect(local1.x, local1.y, local1.z + 0.2, 2, 85, false, 1.5)
  end
  Fadeout(true, false, 1, 10)
  WaitFade()
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  DeleteEffect(local1.efe5)
  SetUnitMotion(local1.OUGONTYUU, 8)
  SetUnitFixMotionFlag(local1.OUGONTYUU, false)
  WaitTime(0.5)
  Fadein(true, false, 30)
  if GetJob(0) == 2 or GetJob(0) == 9 then
    local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
    CreateEffect(local1.x, local1.y, local1.z + 0.2, 2, 85, false, 1.5)
    PlaySe(131)
    WaitFrame(1)
    StopSe(-1, 60)
  end
  WaitFade()
  WaitTime(1)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  SetEventMoveSpeedRate(0, 0.5)
  MoveCamera(30, -0.1, 0, 0.1, true)
  if GetJob(0) == 2 or GetJob(0) == 9 then
    MoveUnit(0, local1.x - 0.2, local1.y, local1.z + 0.2)
    WaitMoveUnit(0)
    SetUnitDir(0, 2)
  end
  WaitTime(1)
  StartAutoEmotion(0, 36, 1)
  PlaySe(55)
  WaitTime(1.5)
  SetMes(2)
  SetUnitAlpha(local1.OUGONTYUU, 0, 1)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  MoveUnit(local1.RUCIFY, 0.2, 0, 0.1, true)
  MoveUnit(local1.HEROINE, 0.5, 0, -0.1, true)
  WaitUnitAlpha(local1.OUGONTYUU)
  WaitMoveUnit(local1.RUCIFY)
  UnloadUnit(local1.OUGONTYUU)
  WaitTime(0.3)
  local1.x, local1.y, local1.z = local3(0, local1.RUCIFY)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(3)
  WaitTime(0.5)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  SetUnitDir(0, 3)
  SetMes(4)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, local1.HEROINE)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = local3(local1.RUCIFY, local1.HEROINE)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(6)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, 0)
  StartAutoEmotion(local1.RUCIFY, 5, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  TurnToUnit(0, local1.RUCIFY)
  local1.x, local1.y, local1.z = local3(0, local1.RUCIFY)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  HideParty(1, false)
  HideParty(2, false)
  UnloadMesData()
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  SetFieldBgmNo(4)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  PlacePartyNearHero()
  SetFieldBgmNo(4)
  SetGameProgress(402)
  SetMainQuestID(23)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
  OffGameFlag(4001)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OffGameFlag(4004)
end
