Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1001-1063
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

  local local3, local4, local5
  OnGameFlag(1919)
  SetMainQuestID(68)
  ChangeMap(14, 2, 0)
  WaitFrame(30)
  DeleteAllEnemy()
  DispExtraCharacter(false)
  HideParty(1, true)
  HideParty(2, true)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(0, 7.3, 0.0078, -10.3)
  SetUnitPos(local1.RUCIFY, 7.3, 0.0078, -10.3)
  SetUnitPos(local1.LICIRU, 7.3, 0.0078, -10.3)
  SetUnitAlpha(0, 0, 0)
  SetUnitAlpha(local1.RUCIFY, 0, 0)
  SetUnitAlpha(local1.LICIRU, 0, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetUnitDir(local1.RUCIFY, 1)
  OnGameFlag(4000)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  EventCameraMode()
  SetCameraPos(7.3169, 0.0078, -9.8861)
  LoadMesData("s0031.msg")
  Fadein(true, false, 60)
  WaitFade()
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  SetEventMoveSpeedRate(local1.LICIRU, 0.5)
  MoveUnit(0, 7.3169, 0.0078, -9.5361)
  SetUnitAlpha(0, 1, 1)
  WaitTime(0.5)
  MoveUnit(local1.RUCIFY, 7.6015, 0.0078, -9.8623)
  SetUnitAlpha(local1.RUCIFY, 1, 1)
  WaitTime(0.5)
  MoveUnit(local1.LICIRU, 7.0376, 0.0078, -9.7923)
  SetUnitAlpha(local1.LICIRU, 1, 1)
  WaitTime(1.5)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(1.5)
  SetMes(48)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  UnloadMesData()
  ClearTalkInfo()
  OffGameFlag(4000)
  OffGameFlag(4006)
  AddGuildFame(50)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  DispExtraCharacter(true)
  Fadein(true, true, 60)
  WaitFade()
end
