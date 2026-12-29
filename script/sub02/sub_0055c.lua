OnGameFlag(4015)
Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
HideParty(0, true)
HideParty(1, true)
HideParty(2, true)
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 1003-1005
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1007-1013
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1015-1018
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1021-1052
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

  OnGameFlag(4001)
  OnGameFlag(4000)
  local1.x = 0
  local1.UNITHERO = LoadUnit(0, 1, 0)
  UnloadParts(local1.UNITHERO, 4)
  UnloadParts(local1.UNITHERO, 3)
  if SearchPartyMember(1) == true then
    local1.FPC1 = LoadUnit(1, 18, 0)
    UnloadParts(local1.FPC1, 4)
    UnloadParts(local1.FPC1, 3)
    local1.x = local1.x + 1
  end
  if SearchPartyMember(2) == true then
    if local1.x == 1 then
      local1.FPC2 = LoadUnit(2, 1, 0)
      UnloadParts(local1.FPC2, 4)
      UnloadParts(local1.FPC2, 3)
      local1.x = local1.x + 1
    else
      local1.FPC1 = LoadUnit(2, 1, 0)
      UnloadParts(local1.FPC1, 4)
      UnloadParts(local1.FPC1, 3)
      local1.x = local1.x + 1
    end
  end
  if SearchPartyMember(3) == true and 2 > local1.x then
    if local1.x == 1 then
      local1.FPC2 = LoadUnit(3, 1, 0)
      UnloadParts(local1.FPC2, 4)
      UnloadParts(local1.FPC2, 3)
      local1.x = local1.x + 1
    else
      local1.FPC1 = LoadUnit(3, 1, 0)
      UnloadParts(local1.FPC1, 4)
      UnloadParts(local1.FPC1, 3)
      local1.x = local1.x + 1
    end
  end
  if SearchPartyMember(4) == true and 2 > local1.x then
    if local1.x == 1 then
      local1.FPC2 = LoadUnit(4, 1, 0)
      UnloadParts(local1.FPC2, 4)
      UnloadParts(local1.FPC2, 3)
      local1.x = local1.x + 1
    else
      local1.FPC1 = LoadUnit(4, 1, 0)
      UnloadParts(local1.FPC1, 4)
      UnloadParts(local1.FPC1, 3)
      local1.x = local1.x + 1
    end
  end
  local1.SUC = LoadUnit(19, 54, 0)
  local1.INC = LoadUnit(19, 58, 0)
  SetUnitAlpha(local1.SUC, 0.5, 0.03333333333333333)
  SetUnitAlpha(local1.INC, 0.5, 0.03333333333333333)
  local1.x, local1.y, local1.z = -3.22, 0.0078, 3.8
  local1.x2, local1.y, local1.z2 = -4.5, 0.0078, 1.5
  SetUnitPos(local1.UNITHERO, local1.x + 0 + 0.7, local1.y, local1.z + 0 - 0.35)
  if local1.FPC1 ~= NULL then
    SetUnitPos(local1.FPC1, local1.x + 0.2 + 0.8, local1.y, local1.z - 0.1 - 0.35)
  end
  if local1.FPC2 ~= NULL then
    SetUnitPos(local1.FPC2, local1.x + 0.4 + 0.9, local1.y, local1.z - 0.3 - 0.35)
  end
  SetUnitPos(local1.SUC, local1.x2 - 0.05, local1.y, local1.z2 + 0.05)
  SetUnitPos(local1.INC, local1.x2 + 0.05, local1.y, local1.z2 - 0.05)
  local1.x3, local1.y3, local1.z3 = GetUnitOffset(local1.SUC)
  SetUnitOffset(local1.SUC, local1.x3 - 0, local1.y3 + 0.05, local1.z3 + 0)
  local1.x3, local1.y3, local1.z3 = GetUnitOffset(local1.INC)
  SetUnitOffset(local1.INC, local1.x3 + 0, local1.y3 + 0.05, local1.z3 - 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  EventCameraMode()
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  LoadMesData("s0055.msg")
  SetUnitDir(local1.UNITHERO, 3)
  SetUnitDir(local1.INC, 1)
  SetUnitDir(local1.SUC, 1)
  local1.camera = GetCameraDist()
  ChangeCameraDist(120, 1)
  Fadein(true, false, 60)
  WaitFade()
  SetEventMoveSpeedRate(local1.UNITHERO, 0.6)
  MoveUnit(local1.UNITHERO, local1.x + 0, local1.y, local1.z + 0)
  WaitTime(0.3)
  if local1.FPC1 ~= NULL then
    SetEventMoveSpeedRate(local1.FPC1, 0.5)
    MoveUnit(local1.FPC1, local1.x + 0.25, local1.y, local1.z - 0.1)
  end
  if local1.FPC2 ~= NULL then
    SetEventMoveSpeedRate(local1.FPC2, 0.5)
    MoveUnit(local1.FPC2, local1.x + 0.4, local1.y, local1.z - 0.3)
  end
  WaitMoveUnit(local1.UNITHERO)
  SetUnitDir(local1.UNITHERO, 3)
  WaitTime(0.5)
  StopBgm(120)
  StartAutoEmotion(local1.UNITHERO, 0, 1, 96, true)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  if local1.FPC1 ~= NULL then
    SetUnitDir(local1.FPC1, 3)
    StartAutoEmotion(local1.FPC1, 0, 1, 96, true)
  end
  if local1.FPC2 ~= NULL then
    SetUnitDir(local1.FPC2, 3)
    StartAutoEmotion(local1.FPC2, 0, 1, 96, true)
  end
  if local1.FPC1 ~= NULL or local1.FPC2 ~= NULL then
    WaitTime(0.5)
    WaitTime(0.5)
  end
  ChangeCameraDist(130, 60)
  MoveCameraBetween(local1.INC, local1.SUC, 60)
  WaitMoveCamera()
  PlaySe(92)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SUC)
  CreateEffect(local1.x, local1.y, local1.z, 2, 120, false, 1.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.INC)
  CreateEffect(local1.x, local1.y, local1.z, 2, 120, false, 1.5)
  SetUnitAlpha(local1.INC, 0.9, 0.5)
  SetUnitAlpha(local1.SUC, 0.9, 0.5)
  WaitTime(0.5)
  SetUnitAlpha(local1.INC, 0.5, 0.5)
  SetUnitAlpha(local1.SUC, 0.5, 0.5)
  WaitTime(0.5)
  PlayBgm(27)
  SetMesAsync(28)
  SetUnitAlpha(local1.INC, 0.1, 0.5)
  SetUnitAlpha(local1.SUC, 0.1, 0.5)
  local1.cnt = 0
  while local1.cnt <= 30 do
    local1.x, local1.y, local1.z = GetUnitOffset(local1.INC)
    local1.y = local1.y + local1.cnt * 1.0E-4
    SetUnitOffset(local1.INC, local1.x, local1.y, local1.z)
    local1.x, local1.y, local1.z = GetUnitOffset(local1.SUC)
    local1.y = local1.y + local1.cnt * 1.0E-4
    SetUnitOffset(local1.SUC, local1.x, local1.y, local1.z)
    Pass()
    local1.cnt = local1.cnt + 1
  end
  SetUnitAlpha(local1.INC, 0.9, 0.5)
  SetUnitAlpha(local1.SUC, 0.9, 0.5)
  local1.cnt = 30
  while local1.cnt >= 0 do
    local1.x, local1.y, local1.z = GetUnitOffset(local1.INC)
    local1.y = local1.y + local1.cnt * 1.0E-4
    SetUnitOffset(local1.INC, local1.x, local1.y, local1.z)
    local1.x, local1.y, local1.z = GetUnitOffset(local1.SUC)
    local1.y = local1.y + local1.cnt * 1.0E-4
    SetUnitOffset(local1.SUC, local1.x, local1.y, local1.z)
    Pass()
    local1.cnt = local1.cnt - 1
  end
  SetUnitAlpha(local1.INC, 0.5, 0.5)
  SetUnitAlpha(local1.SUC, 0.5, 0.5)
  local1.cnt = 0
  while local1.cnt <= 15 do
    local1.x, local1.y, local1.z = GetUnitOffset(local1.INC)
    local1.y = local1.y - local1.cnt * 5.0E-5
    SetUnitOffset(local1.INC, local1.x, local1.y, local1.z)
    local1.x, local1.y, local1.z = GetUnitOffset(local1.SUC)
    local1.y = local1.y - local1.cnt * 5.0E-5
    SetUnitOffset(local1.SUC, local1.x, local1.y, local1.z)
    Pass()
    local1.cnt = local1.cnt + 1
  end
  local1.cnt = 15
  while local1.cnt >= 0 do
    local1.x, local1.y, local1.z = GetUnitOffset(local1.INC)
    local1.y = local1.y - local1.cnt * 5.0E-5
    SetUnitOffset(local1.INC, local1.x, local1.y, local1.z)
    local1.x, local1.y, local1.z = GetUnitOffset(local1.SUC)
    local1.y = local1.y - local1.cnt * 5.0E-5
    SetUnitOffset(local1.SUC, local1.x, local1.y, local1.z)
    Pass()
    local1.cnt = local1.cnt - 1
  end
  WaitMes()
  WaitTime(0.5)
  SetUnitMotion(local1.INC, 7)
  SetUnitFixMotionFlag(local1.INC, false)
  SetUnitMotion(local1.SUC, 7)
  SetUnitFixMotionFlag(local1.SUC, false)
  SetUnitDir(local1.INC, 2)
  SetUnitDir(local1.SUC, 0)
  local1.cnt = 0
  while local1.cnt <= 30 do
    local1.x, local1.y, local1.z = GetUnitPos(local1.INC)
    local1.x = local1.x - local1.cnt * 2.0E-4
    local1.z = local1.z + local1.cnt * 2.0E-4
    SetUnitPos(local1.INC, local1.x, local1.y, local1.z)
    local1.x, local1.y, local1.z = GetUnitPos(local1.SUC)
    local1.x = local1.x + local1.cnt * 2.0E-4
    local1.z = local1.z - local1.cnt * 2.0E-4
    SetUnitPos(local1.SUC, local1.x, local1.y, local1.z)
    Pass()
    local1.cnt = local1.cnt + 1
    if local1.cnt == 20 then
      PlaySe(119)
    end
  end
  local1.x, local1.y, local1.z = GetUnitPos(local1.SUC)
  CreateEffect(local1.x, local1.y, local1.z, 2, 128, false, 1.5)
  local1.cnt = 30
  while local1.cnt >= 0 do
    local1.x, local1.y, local1.z = GetUnitPos(local1.INC)
    local1.x = local1.x - local1.cnt * 2.0E-4
    local1.z = local1.z + local1.cnt * 2.0E-4
    SetUnitPos(local1.INC, local1.x, local1.y, local1.z)
    local1.x, local1.y, local1.z = GetUnitPos(local1.SUC)
    local1.x = local1.x + local1.cnt * 2.0E-4
    local1.z = local1.z - local1.cnt * 2.0E-4
    SetUnitPos(local1.SUC, local1.x, local1.y, local1.z)
    Pass()
    local1.cnt = local1.cnt - 1
  end
  PlaySe(92)
  MoveCamera(60, -0.2, 0, -0.2, true)
  SetUnitMotion(local1.INC, 7)
  SetUnitFixMotionFlag(local1.INC, false)
  SetUnitMotion(local1.SUC, 7)
  SetUnitFixMotionFlag(local1.SUC, false)
  SetUnitDir(local1.SUC, 3)
  SetUnitDir(local1.INC, 3)
  WaitTime(0.1)
  SetUnitDir(local1.SUC, 2)
  SetUnitDir(local1.INC, 0)
  WaitTime(0.1)
  SetUnitDir(local1.SUC, 1)
  SetUnitDir(local1.INC, 1)
  SetUnitMotion(local1.INC, 1)
  SetUnitFixMotionFlag(local1.INC, false)
  SetUnitMotion(local1.SUC, 1)
  SetUnitFixMotionFlag(local1.SUC, false)
  SetUnitDir(local1.INC, 1)
  SetUnitDir(local1.SUC, 1)
  local1.cnt = 0
  while local1.cnt <= 30 do
    local1.x, local1.y, local1.z = GetUnitPos(local1.INC)
    local1.x = local1.x - 0.02 * (local1.cnt / 30)
    local1.z = local1.z - 0.02 * (local1.cnt / 30)
    SetUnitPos(local1.INC, local1.x, local1.y, local1.z)
    local1.x, local1.y, local1.z = GetUnitPos(local1.SUC)
    local1.x = local1.x - 0.02 * (local1.cnt / 30)
    local1.z = local1.z - 0.02 * (local1.cnt / 30)
    SetUnitPos(local1.SUC, local1.x, local1.y, local1.z)
    Pass()
    local1.cnt = local1.cnt + 1
  end
  local1.cnt = 30
  while local1.cnt >= 0 do
    local1.x, local1.y, local1.z = GetUnitPos(local1.INC)
    local1.x = local1.x - 0.02
    local1.z = local1.z - 0.02
    SetUnitPos(local1.INC, local1.x, local1.y, local1.z)
    local1.x, local1.y, local1.z = GetUnitPos(local1.SUC)
    local1.x = local1.x - 0.02
    local1.z = local1.z - 0.02
    SetUnitPos(local1.SUC, local1.x, local1.y, local1.z)
    Pass()
    local1.cnt = local1.cnt - 1
  end
  StopBgm(120)
  WaitTime(1.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  MoveCamera(30, local1.x - 0.11, local1.y, local1.z + -0.25 - 0.11)
  WaitMoveCamera()
  WaitTime(0.1)
  StartAutoEmotion(local1.UNITHERO, 0, 1, 96, true)
  SetEventMoveSpeedRate(local1.UNITHERO, 1)
  MoveUnit(local1.UNITHERO, -0.11, 0, -0.11, true)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(29)
  WaitTime(0.5)
  PlayBgm(5, 0)
  SetBgmVolume(127, 120)
  Fadeout(true, true, 0, 60)
  WaitFade()
  UnloadUnit(local1.SUC)
  UnloadUnit(local1.INC)
  if local1.FPC1 ~= NULL then
    UnloadUnit(local1.FPC1)
    DPRINT("A")
  end
  if local1.FPC2 ~= NULL then
    UnloadUnit(local1.FPC2)
    DPRINT("A")
  end
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  UnloadMesData()
  ClearTalkInfo()
  OnGameFlag(1945)
  CharCameraMode(0)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  UnloadUnit(local1.UNITHERO)
  HideParty(0, false)
  HideParty(1, false)
  HideParty(2, false)
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitDir(0, 3)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4001)
  OffGameFlag(4000)
end
