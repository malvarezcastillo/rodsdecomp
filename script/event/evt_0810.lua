do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function PlacePartyNearHero() -- lines 999-1035
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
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
      SetUnitDir(1, GetUnitDir(0))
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
      SetUnitDir(2, GetUnitDir(0))
    end
  end

  local function SetCameraToUnit(unit) -- lines 1039-1045
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local1.camera = GetCameraDist()
  PlayBgm(17)
  ChangeCameraDist(100)
  DeleteAllEnemy()
  LoadMesData("d0810.msg")
  HideParty(1, true)
  HideParty(2, true)
  SetUnitPos(0, -0.06, 0.5081, -10.41)
  SetUnitDir(0, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  CharCameraMode(0)
  SetCameraToUnit(0)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  MoveUnit(0, -0.6, 0, 1.2, true)
  WaitTime(1.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  AddGuildFame(300)
  SetGameProgress(900)
  SetMainQuestID(76)
  UnloadMesData()
  HideParty(1, false)
  HideParty(2, false)
  OffGameFlag(204)
  OffGameFlag(4001)
  OnGameFlag(205)
  OffGameFlag(4000)
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(GetWorkValue(0), 1)
  WaitCameraDist()
  SetFieldBgmNo(17)
  Fadein(true, true, 60)
  WaitFade()
end
