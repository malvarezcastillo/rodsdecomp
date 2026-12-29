Fadeout(true, true, 0, 60)
WaitFade()
ChangeMap(9, 3, 0)
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1009-1065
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

  local local3, local4, local5
  OnGameFlag(4000)
  OnGameFlag(4001)
  OnGameFlag(4015)
  LoadMesData("s0008g.msg")
  DispExtraCharacter(false)
  local1.LICIRU = LoadUnit(4, 19)
  local1.RUCIFY = LoadUnit(2, 1)
  SetUnitPos(0, 12.07, 0.0078, -10.246)
  local3, local4, local5 = GetUnitPos(0)
  SetUnitPos(local1.LICIRU, local3 + 0.4, local4, local5 - 0.2)
  SetUnitPos(local1.RUCIFY, local3 + 0.2, local4, local5 - 0.4)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitDir(0, 3)
  SetUnitDir(local1.LICIRU, 0)
  SetUnitDir(local1.RUCIFY, 0)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local3, local4, local5 = GetUnitPos(0)
  SetCameraPos(local3 + 0.2, local4, local5 - 0.4)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeMap(9, 0, 0)
  SetUnitPos(0, -12.5107, 0.0078, -12.9375)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(8)
  WaitTime(0.5)
  AddGuildFame(50)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  OffGameFlag(4000)
  OffGameFlag(4001)
  OffGameFlag(4015)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  PlacePartyNearHero()
  OnGameFlag(1910)
  SetMainQuestID(79)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
