do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 995-1057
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
  Fadeout(true, true, 0, 60)
  WaitFade()
  DeleteAllEnemy()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0091j.msg")
  HideParty(1, true)
  HideParty(2, true)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitDir(0, 1)
  SetUnitPos(0, 5.6, 0.0078, -7.32)
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  EventCameraMode()
  local3, local4, local5 = GetUnitPos(0)
  SetCameraPos(local3, local4, local5 - 0.25)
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
  WaitTime(1)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(0)
  CreateEffect(local3, local4, local5, 2, 33)
  WaitTime(0.3)
  PlaySe(42)
  Fadeout(true, false, 1, 60)
  WaitFade()
  WaitTime(1)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(12)
  WaitTime(1)
  SetMes(13)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(1)
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(1)
  SetMes(18)
  WaitTime(0.5)
  AddItem(22, 25, 1)
  PlaySe(4, 127)
  SetMes(19)
  WaitTime(0.5)
  AddGuildFame(50)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  OnGameFlag(1835)
  SetQuestID(-1)
  SetQuestTown(-1)
  ClearTalkInfo()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(4)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
