LoadMesData("msg_bar_master.msg")
SetBranch(0)
SetMes(10)
WaitTime(0.5)
if GetBranchResult() == 0 then
  SetMes(11)
  WaitTime(0.5)
  if GetQuestID() == 1 then
    OffGameFlag(401)
  elseif GetQuestID() == 2 then
    OffGameFlag(406)
  elseif GetQuestID() == 3 then
    OffGameFlag(411)
  elseif GetQuestID() == 4 then
    OffGameFlag(416)
    OffGameFlag(417)
  elseif GetQuestID() == 34 then
    OffGameFlag(731)
  elseif GetQuestID() == 36 then
    OffGameFlag(756)
    OffGameFlag(758)
    OffGameFlag(759)
    OffGameFlag(760)
    OffGameFlag(761)
  elseif GetQuestID() == 6 then
    OffGameFlag(426)
  elseif GetQuestID() == 7 then
    OffGameFlag(431)
  elseif GetQuestID() == 9 then
    OffGameFlag(441)
    OffGameFlag(444)
    OffGameFlag(445)
  elseif GetQuestID() == 47 then
    OffGameFlag(951)
    OffGameFlag(953)
    OffGameFlag(954)
    OffGameFlag(955)
  elseif GetQuestID() == 63 then
    OffGameFlag(1221)
    OffGameFlag(1224)
    if GetItemNum(22, 18) >= 1 then
      SubItem(22, 18, 1)
    end
  elseif GetQuestID() == 79 then
    OffGameFlag(1599)
  elseif GetQuestID() == 11 then
    OffGameFlag(501)
  elseif GetQuestID() == 12 then
    OffGameFlag(504)
  elseif GetQuestID() == 13 then
    OffGameFlag(507)
    OffGameFlag(508)
    OffGameFlag(509)
    if GetItemNum(22, 8) >= 1 then
      SubItem(22, 8, 1)
    end
  elseif GetQuestID() == 14 then
    OffGameFlag(512)
    OffGameFlag(513)
  elseif GetQuestID() == 15 then
    OffGameFlag(516)
  elseif GetQuestID() == 38 then
    OffGameFlag(786)
  elseif GetQuestID() == 16 then
    OffGameFlag(519)
  elseif GetQuestID() == 17 then
    OffGameFlag(524)
    if GetItemNum(22, 9) >= 1 then
      SubItem(22, 9, 1)
    end
  elseif GetQuestID() == 18 then
    OffGameFlag(529)
    OffGameFlag(530)
    OffGameFlag(531)
    OffGameFlag(532)
    if GetItemNum(22, 10) >= 1 then
      SubItem(22, 10, 1)
    end
  elseif GetQuestID() == 19 then
    OffGameFlag(537)
    OffGameFlag(538)
    OffGameFlag(539)
    OffGameFlag(540)
    if GetItemNum(22, 11) >= 1 then
      SubItem(22, 11, 1)
    end
    if GetItemNum(22, 12) >= 1 then
      SubItem(22, 12, 1)
    end
  elseif GetQuestID() == 33 then
    OffGameFlag(721)
  elseif GetQuestID() == 78 then
    OffGameFlag(1593)
  elseif GetQuestID() == 26 then
    OffGameFlag(563)
    OffGameFlag(564)
    OffGameFlag(566)
    OffGameFlag(567)
    OffGameFlag(568)
  elseif GetQuestID() == 27 then
    OffGameFlag(572)
    OffGameFlag(573)
    OffGameFlag(575)
    OffGameFlag(576)
    if GetItemNum(22, 14) >= 1 then
      SubItem(22, 14, 1)
    end
    if GetItemNum(22, 15) >= 1 then
      SubItem(22, 15, 1)
    end
  elseif GetQuestID() == 28 then
    OffGameFlag(580)
    OffGameFlag(581)
    OffGameFlag(583)
    OffGameFlag(584)
  elseif GetQuestID() == 29 then
    OffGameFlag(588)
  elseif GetQuestID() == 30 then
    OffGameFlag(551)
    OffGameFlag(552)
    OffGameFlag(553)
    OffGameFlag(554)
    if GetItemNum(22, 16) >= 1 then
      SubItem(22, 16, 1)
    end
  elseif GetQuestID() == 88 then
    OffGameFlag(1802)
  end
  SetQuestID(-1)
  SetQuestTown(-1)
elseif GetBranchResult() == 1 then
  SetMes(12)
  WaitTime(0.5)
end
UnloadMesData()
