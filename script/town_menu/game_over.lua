if CheckGameFlag(4016) == true then
  if GetGameProgress() == 202 and CheckGameFlag(3) == true then
    PartyIn(2, 2)
  end
  if GetGameProgress() < 304 and CheckGameFlag(9) == true then
    GuildPartyOut(3)
    PartyIn(2, 2)
  end
  if CheckGameFlag(996) == true and CheckGameFlag(998) == true and CheckGameFlag(1000) == false then
    PartyIn(2, GetWorkValue(0))
    OffGameFlag(998)
  end
  if CheckGameFlag(844) == true and CheckGameFlag(846) == true and CheckGameFlag(847) == false then
    PartyIn(1, GetWorkValue(1))
    PartyIn(2, GetWorkValue(2))
    OffGameFlag(846)
  end
  if GetGameProgress() == 506 and CheckGameFlag(17) == true then
    PartyIn(1, GetWorkValue(0))
    PartyIn(2, GetWorkValue(1))
  end
  if GetGameProgress() == 802 then
    OffGameFlag(25)
  end
  if GetGameProgress() >= 900 and GetGameProgress() < 1000 then
    if CheckGameFlag(319) == false then
      OffGameFlag(323)
    end
    if CheckGameFlag(320) == false then
      OffGameFlag(324)
    end
  end
  if GetGameProgress() == 901 then
    OffGameFlag(27)
  end
  if CheckGameFlag(1973) == true and CheckGameFlag(1971) == false then
    UnitStatusRefresh(1)
    UnitStatusRefresh(2)
    GuildPartyOut(2)
    GuildPartyOut(4)
    PartyIn(1, GetWorkValue(1))
    PartyIn(2, GetWorkValue(2))
    OffGameFlag(1973)
  end
  if GetGameProgress() >= 1100 and GetGameProgress() <= 1200 then
    GuildPartyOut(3)
  end
  OffGameFlag(3)
  OffGameFlag(5)
  OffGameFlag(9)
  OffGameFlag(11)
  OffGameFlag(13)
  OffGameFlag(16)
  OffGameFlag(17)
  OffGameFlag(20)
  OffGameFlag(22)
  OffGameFlag(25)
  OffGameFlag(27)
  OffGameFlag(39)
  OffGameFlag(4016)
  OffGameFlag(4004)
  AllStatusRefresh()
end
