Fadeout(true, true, 0, 60)
WaitFade()
MoveUnit(0, 0, 0, 0, true)
WaitMoveUnit(0)
OnGameFlag(4001)
OnGameFlag(4000)
DeleteAllEnemy()
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 1004-1006
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1008-1014
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1016-1019
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1022-1053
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

  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  LoadMesData("d0456.msg")
  EventCameraMode()
  local1.HEROINE = LoadUnit(20, 66)
  local1.LICIRU = LoadUnit(4, 18, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  local1.x, local1.y, local1.z = 0.06, 0.0078, -9.850000000000001
  SetCameraPos(-0.1997, local1.y, -10.7485)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.LICIRU, 2)
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitPos(local1.HEROINE, local1.x - 0.2, local1.y, local1.z + 0.5)
  SetUnitPos(local1.LICIRU, local1.x - 0.4, local1.y, local1.z + 0.2)
  StartEmotion(0, 10)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.LICIRU, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 15)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetGameProgress(416)
  ChangeMap(35, 8, 0)
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.LICIRU)
  HideParty(1, false)
  HideParty(2, false)
  SetUnitPos(0, -0.12, 0.0078, -9)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  PartyIn(0, 0)
  CharCameraMode(0)
  SetUnitDir(0, 3)
  PlacePartyNearHero()
  DispExtraCharacter(true)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4001)
  OffGameFlag(4000)
end
