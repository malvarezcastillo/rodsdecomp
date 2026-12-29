if GetJob(0) == 5 then
  ChangeScript("/script/guild/gld_jobchg_asa.lbn")
  return
elseif GetJob(0) == 12 then
  ChangeScript("/script/guild/gld_limit_asa.lbn")
  return
else
  ChangeScript("/script/guild/gld_jobchg_thf.lbn")
  return
end
