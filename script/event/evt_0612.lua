Fadeout(true, true, 0, 60)
WaitFade()
OnGameFlag(4001)
OnGameFlag(4000)
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1015-1071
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

  local function GetMidpoint(unit1, unit2) -- lines 1075-1087
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1091-1113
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

  local function TurnToUnit(unit, target) -- lines 1115-1145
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

  Fadeout(true, true, 0, 60)
  WaitFrame(30)
  DeleteAllEnemy()
  WaitFade()
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  OnGameFlag(4015)
  LoadMesData("d0612.msg")
  OnGameFlag(4000)
  HideParty(1, true)
  HideParty(2, true)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(local1.RUCIFY, 2.95, 0.0078, -4.38)
  SetUnitPos(0, 3.15, 0.0078, -4.1)
  SetUnitPos(local1.LICIRU, 2.75, 0.0078, -3.93)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.LICIRU, 3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  EventCameraMode()
  SetCameraPos(3, 0.0078, -4.3)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  TurnToUnit(local1.RUCIFY, 0)
  WaitTime(0.5)
  local local6, local7, local8 = GetMidpoint(0, local1.RUCIFY)
  MoveCamera(20, local6, local7, local8 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  TurnToUnit(local1.LICIRU, local1.RUCIFY)
  StartEmotion(0, 29)
  WaitTime(1)
  EndEmotion(0)
  WaitTime(0.5)
  WaitTime(1)
  MoveCamera(90, 1, 0, 0, true)
  MoveUnit(0, 2, local7, 0.3, true)
  MoveUnit(local1.LICIRU, 2, local7, 0.3, true)
  MoveUnit(local1.RUCIFY, 2, local7, 0.3, true)
  Fadeout(true, false, 0, 90)
  SetBgmVolume(48, 90)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.RUCIFY)
  HideParty(1, false)
  HideParty(2, false)
  AddGuildFame(300)
  SetGameProgress(700)
  SetMainQuestID(66)
  UnloadMesData()
  SetContinueTown(3)
  OffGameFlag(204)
  OnGameFlag(205)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OffGameFlag(4004)
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  SetFieldBgmNo(8)
  PlayBgm(8)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  Fadein(true, true, 60)
  SetBgmVolume(127, 60)
  WaitFade()
end
