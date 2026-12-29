do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 995-1007
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1011-1033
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

  local function TurnToUnit(unit, target) -- lines 1035-1065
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

  DispExtraCharacter(false)
  HideParty(1, true)
  HideParty(2, true)
  if SearchUnitID(4) ~= -1 then
    UnloadUnit(SearchUnitID(4))
  end
  if SearchUnitID(2) ~= -1 then
    UnloadUnit(SearchUnitID(2))
  end
  if SearchUnitID(3) ~= -1 then
    UnloadUnit(SearchUnitID(3))
  end
  if SearchUnitID(1) ~= -1 then
    UnloadUnit(SearchUnitID(1))
  end
  if SearchUnitID(20, GetGuildKafra()) ~= -1 then
    UnloadUnit(SearchUnitID(20, GetGuildKafra()))
  end
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  LoadMesData("d0608.msg")
  OnGameFlag(4000)
  HideParty(0, true)
  HideParty(1, true)
  HideParty(2, true)
  local1.UNITHERO = LoadUnit(0, 1, 0)
  local1.HIROINE = LoadUnit(20, 66)
  local1.RUCIFY = LoadUnit(2, 1, 0)
  local1.LICIRU = LoadUnit(4, 19, 0)
  local1.NPC = LoadUnit(20, 46)
  if GetJob(0) == 0 then
    OnGameFlag(2000)
  elseif GetJob(0) == 1 then
    OnGameFlag(2001)
  elseif GetJob(0) == 2 then
    OnGameFlag(2002)
  elseif GetJob(0) == 3 then
    OnGameFlag(2003)
  elseif GetJob(0) == 4 then
    OnGameFlag(2004)
  elseif GetJob(0) == 5 then
    OnGameFlag(2005)
  elseif GetJob(0) == 6 then
    OnGameFlag(2006)
  elseif GetJob(0) == 7 then
    OnGameFlag(2007)
  elseif GetJob(0) == 8 then
    OnGameFlag(2008)
  elseif GetJob(0) == 9 then
    OnGameFlag(2009)
  elseif GetJob(0) == 10 then
    OnGameFlag(2010)
  elseif GetJob(0) == 11 then
    OnGameFlag(2011)
  elseif GetJob(0) == 12 then
    OnGameFlag(2012)
  elseif GetJob(0) == 13 then
    OnGameFlag(2013)
  elseif GetJob(0) == 14 then
    OnGameFlag(2014)
  end
  if GetJob(local1.RUCIFY) == 1 then
    OnGameFlag(2015)
  end
  if GetJob(local1.LICIRU) == 2 then
    OnGameFlag(2016)
  end
  HideParty(0, true)
  HideParty(1, true)
  HideParty(2, true)
  SetUnitPos(local1.UNITHERO, 0.12, 0.0078, 0.81)
  SetUnitPos(local1.RUCIFY, 0.25, 0.0078, 1.22)
  SetUnitPos(local1.LICIRU, 0.45, 0.0078, 0.76)
  SetUnitPos(local1.HIROINE, -0.938, 0.0078, -0.666)
  SetUnitPos(local1.NPC, -0.747, 0.0078, -0.932)
  UnloadParts(local1.LICIRU, 2)
  UnloadParts(local1.UNITHERO, 2)
  UnloadParts(local1.RUCIFY, 2)
  UnloadParts(local1.UNITHERO, 4)
  UnloadParts(local1.UNITHERO, 3)
  UnloadParts(local1.RUCIFY, 4)
  UnloadParts(local1.RUCIFY, 3)
  UnloadParts(local1.LICIRU, 4)
  UnloadParts(local1.LICIRU, 3)
  SetUnitDir(local1.UNITHERO, 3)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitDir(local1.HIROINE, 2)
  SetUnitDir(local1.NPC, 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HIROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("ゲイルズ ", "Gales　", "Gales　", local1.NPC)
  EventCameraMode()
  SetCameraPos(0.3, 0.0078, 0.8)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  MoveCamera(60, -0.8, 0.0078, -0.9)
  WaitMoveCamera()
  StartEmotion(local1.NPC, 22)
  WaitTime(1)
  EndEmotion(local1.NPC)
  WaitTime(0.5)
  StartEmotion(local1.HIROINE, 2)
  WaitTime(1)
  EndEmotion(local1.HIROINE)
  WaitTime(0.5)
  StartEmotion(local1.NPC, 22)
  WaitTime(1)
  EndEmotion(local1.NPC)
  WaitTime(0.5)
  StartEmotion(local1.HIROINE, 29)
  WaitTime(1)
  EndEmotion(local1.HIROINE)
  WaitTime(0.5)
  SetUnitDir(local1.HIROINE, 1)
  SetUnitDir(local1.NPC, 1)
  WaitTime(0.5)
  StartEmotion(local1.NPC, 0)
  StartEmotion(local1.HIROINE, 0)
  PlaySe(41)
  WaitTime(1)
  EndEmotion(local1.NPC)
  EndEmotion(local1.HIROINE)
  WaitTime(0.5)
  MoveCamera(60, 0.8, 0, 1.3, true)
  MoveUnit(local1.NPC, 0.7, 0, 1.2, true)
  MoveUnit(local1.HIROINE, 0.7, 0, 1.2, true)
  WaitMoveUnit(local1.NPC)
  WaitMoveUnit(local1.HIROINE)
  WaitTime(0.5)
  SetMes(15)
  MoveUnit(local1.NPC, 0.01, 0, 0.3, true)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  local local5, local6, local7 = GetMidpoint(local1.UNITHERO, local1.HIROINE)
  MoveCamera(20, local5, local6, local7 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  local5, local6, local7 = GetMidpoint(local1.NPC, local1.LICIRU)
  MoveCamera(20, local5, local6, local7 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  local5, local6, local7 = GetMidpoint(local1.UNITHERO, local1.NPC)
  MoveCamera(20, local5, local6, local7 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(local1.UNITHERO, 10, 1.5)
  WaitTime(2)
  SetMes(3)
  WaitTime(0.5)
  local5, local6, local7 = GetUnitPos(local1.NPC)
  MoveCamera(15, local5, local6, local7 + 0.1 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(local1.NPC, 2, 1)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  StartEmotion(local1.NPC, 1)
  PlaySe(54)
  WaitTime(1)
  EndEmotion(local1.NPC)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  local5, local6, local7 = GetUnitPos(local1.UNITHERO)
  MoveCamera(15, local5, local6, local7 - 0.1 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  local5, local6, local7 = GetUnitPos(local1.NPC)
  MoveCamera(15, local5, local6, local7 + 0.1 + -0.25)
  WaitMoveCamera()
  WaitTime(0.8)
  SetMes(7)
  WaitTime(0.8)
  SetMes(8)
  WaitTime(0.5)
  local5, local6, local7 = GetUnitPos(local1.UNITHERO)
  MoveCamera(15, local5, local6, local7 - 0.1 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  local5, local6, local7 = GetUnitPos(local1.NPC)
  MoveCamera(15, local5, local6, local7 + 0.1 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  local5, local6, local7 = GetUnitPos(local1.UNITHERO)
  MoveCamera(30, local5, local6, local7 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  local5, local6, local7 = GetUnitPos(local1.UNITHERO)
  MoveCamera(15, local5, local6, local7 - 0.1 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetMesAsync(14)
  WaitTime(0.5)
  MoveCamera(40, 0.2, 0, 0.3, true)
  SetEventMoveSpeedRate(local1.UNITHERO, 0.5)
  SetEventMoveSpeedRate(local1.LICIRU, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  MoveUnit(local1.UNITHERO, 0.4, 0, 0.6, true)
  WaitTime(0.5)
  TurnToUnit(local1.LICIRU, local1.UNITHERO)
  TurnToUnit(local1.RUCIFY, local1.UNITHERO)
  WaitTime(0.5)
  TurnToUnit(local1.LICIRU, local1.UNITHERO)
  TurnToUnit(local1.RUCIFY, local1.UNITHERO)
  WaitMoveUnit(local1.UNITHERO)
  ClearMes()
  SetUnitAlpha(local1.UNITHERO, 0, 0.5)
  WaitTime(0.5)
  SetUnitPos(local1.UNITHERO, 10.07, 0.0078, 0.81)
  WaitTime(1)
  StartAutoEmotion(local1.RUCIFY, 5, 1)
  StartAutoEmotion(local1.LICIRU, 5, 1)
  PlaySe(55)
  WaitTime(1.5)
  MoveUnit(local1.LICIRU, 0.1, 0, 0.5, true)
  WaitMoveUnit(local1.LICIRU)
  SetUnitAlpha(local1.LICIRU, 0, 0.5)
  WaitTime(0.5)
  SetUnitPos(local1.LICIRU, 10.07, 0.0078, 0.81)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, local1.HIROINE)
  WaitTime(1)
  MoveUnit(local1.RUCIFY, 0.3, 0, 0.3, true)
  WaitMoveUnit(local1.RUCIFY)
  SetUnitAlpha(local1.RUCIFY, 0, 0.5)
  WaitTime(0.5)
  SetUnitPos(local1.RUCIFY, 10.07, 0.0078, 0.81)
  WaitTime(1)
  local5, local6, local7 = GetUnitPos(local1.HIROINE)
  MoveCamera(40, local5, local6, local7 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(local1.HIROINE, 10, 1.5)
  WaitTime(0.5)
  SetBgmVolume(0, 120)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HIROINE)
  UnloadUnit(local1.NPC)
  UnloadUnit(local1.UNITHERO)
  DispExtraCharacter(true)
  SetGameProgress(605)
  SetMainQuestID(65)
  UnloadMesData()
  OffGameFlag(4000)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  HideParty(0, false)
  HideParty(1, false)
  HideParty(2, false)
  SetContinueTown(2)
  ChangeMap(92, 0, 0)
end
